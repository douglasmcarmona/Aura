// Gameplay Ability System Course - Aura

#include "Player/AuraPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Input/AuraInputComponent.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Interaction/HighlightInterface.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Components/SplineComponent.h"
#include "AuraGameplayTags.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"
#include "NiagaraFunctionLibrary.h"
#include "Actor/MagicCircle.h"
#include "Aura/Aura.h"
#include "GameFramework/Character.h"
#include "UI/Widget/DamageTextComponent.h"

AAuraPlayerController::AAuraPlayerController()
{
	bReplicates = true;
	Spline = CreateDefaultSubobject<USplineComponent>("Spline");
}

void AAuraPlayerController::BeginPlay()
{
	Super::BeginPlay();
	check(AuraContext);

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (Subsystem)
	{
		Subsystem->AddMappingContext(AuraContext, 0);
	}

	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;

	FInputModeGameAndUI InputModeData;
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputModeData.SetHideCursorDuringCapture(false);
	SetInputMode(InputModeData);
	SetControlRotation(FRotator::ZeroRotator);
}

void AAuraPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	CursorTrace();
	AutoRun();
	UpdateMagicCircle();
}

void AAuraPlayerController::AutoRun()
{
	if (!bAutoRunning) return;
	if (APawn* ControlledPawn = GetPawn())
	{
		const FVector LocationOnSpline = Spline->FindLocationClosestToWorldLocation(ControlledPawn->GetActorLocation(), ESplineCoordinateSpace::World);
		const FVector Direction = Spline->FindDirectionClosestToWorldLocation(LocationOnSpline, ESplineCoordinateSpace::World);
		ControlledPawn->AddMovementInput(Direction);
		const float DistanceToDestination = (LocationOnSpline - CachedDestination).Length();
		if (DistanceToDestination <= AutoRunAcceptanceRadius)
		{
			bAutoRunning = false;
		}
	}
}

void AAuraPlayerController::UpdateMagicCircle()
{
	if (!IsValid(MagicCircle)) return;
	MagicCircle->SetActorLocation(CursorHit.ImpactPoint);	
}

bool AAuraPlayerController::IsValidHighlightActor(const AActor* Actor) const
{
	return IsValid(Actor) && Actor->Implements<UHighlightInterface>();
}

void AAuraPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UAuraInputComponent* AuraInputComponent = CastChecked<UAuraInputComponent>(InputComponent);
	AuraInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAuraPlayerController::Move);
	AuraInputComponent->BindAction(ShiftAction, ETriggerEvent::Started, this, &AAuraPlayerController::ShiftPressed);
	AuraInputComponent->BindAction(ShiftAction, ETriggerEvent::Completed, this, &AAuraPlayerController::ShiftReleased);
	AuraInputComponent->BindAbilityActions(InputConfigSource, this, &ThisClass::AbilityInputPressed, &ThisClass::AbilityInputReleased, &ThisClass::AbilityInputHeld);
}

void AAuraPlayerController::Move(const FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisValue = InputActionValue.Get<FVector2D>();
	const FRotator YawRotation = FRotator(0.f, GetControlRotation().Yaw, 0.f);

	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->AddMovementInput(Forward, InputAxisValue.Y);
		ControlledPawn->AddMovementInput(Right, InputAxisValue.X);
	}
}

void AAuraPlayerController::CursorTrace()
{
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FAuraGameplayTags::Get().Player_Block_CursorTrace))
	{
		if (IsValidHighlightActor(LastActor)) IHighlightInterface::Execute_UnhighlightActor(LastActor);		
		if (IsValidHighlightActor(ThisActor)) IHighlightInterface::Execute_UnhighlightActor(ThisActor);		
		
		LastActor = nullptr;
		ThisActor = nullptr;
		return;
	}

	const ECollisionChannel TraceChannel = IsValid(MagicCircle) ? ECC_VisibilityWithExceptions : ECC_Visibility;
	GetHitResultUnderCursor(TraceChannel, false, CursorHit);
	if (!CursorHit.bBlockingHit) return;

	LastActor = ThisActor;
	if (IsValidHighlightActor(CursorHit.GetActor()))
	{
		ThisActor = CursorHit.GetActor();
	}
	else
	{
		ThisActor = nullptr;
	}

	if (LastActor != ThisActor)
	{
		if (IsValidHighlightActor(LastActor)) IHighlightInterface::Execute_UnhighlightActor(LastActor);
		if (IsValidHighlightActor(ThisActor)) IHighlightInterface::Execute_HighlightActor(ThisActor);
	}
}

void AAuraPlayerController::AbilityInputPressed(FGameplayTag InputTag)
{
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FAuraGameplayTags::Get().Player_Block_InputPressed)) return;
	
	if (InputTag.MatchesTagExact(FAuraGameplayTags::Get().Input_LMB))
	{
		if (IsValid(ThisActor))
		{
			TargetingStatus = ThisActor->ActorHasTag(FName("Enemy")) ? TargetingEnemy : TargetingNonEnemy;		
		}
		else
		{
			TargetingStatus = NotTargeting;
		}
		bAutoRunning = false;		
	}
	if (GetAuraASC()) GetAuraASC()->AbilityInputPressed(InputTag);
}

void AAuraPlayerController::AbilityInputReleased(FGameplayTag InputTag)
{
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FAuraGameplayTags::Get().Player_Block_InputReleased)) return;
	
	if (GetAuraASC())
	{
		GetAuraASC()->AbilityInputReleased(InputTag);
	}

	if (!InputTag.MatchesTagExact(FAuraGameplayTags::Get().Input_LMB)) return;	

	if (TargetingStatus != TargetingEnemy && !bShiftKeyDown)
	{
		APawn* ControlledPawn = GetPawn();
		if (FollowTime <= ShortPressThreshold && ControlledPawn)
		{
			if (IsValidHighlightActor(ThisActor))
			{
				IHighlightInterface::Execute_SetMoveToLocation(ThisActor, CachedDestination);
			}
			else if (ClickNiagaraSystem && GetAuraASC() && !GetAuraASC()->HasMatchingGameplayTag(FAuraGameplayTags::Get().Player_Block_InputPressed))
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ClickNiagaraSystem, CachedDestination);
			}
			
			if (UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously(this, ControlledPawn->GetActorLocation(), CachedDestination))
			{
				Spline->ClearSplinePoints();
				for (const FVector& Point : NavPath->PathPoints)
				{
					Spline->AddSplinePoint(Point, ESplineCoordinateSpace::World);
				}
				if (!NavPath->PathPoints.IsEmpty())
				{
					CachedDestination = NavPath->PathPoints.Last();
				}
				bAutoRunning = true;
			}
			
			TargetingStatus = NotTargeting;
		}
		FollowTime = 0.f;
	}
}

void AAuraPlayerController::AbilityInputHeld(FGameplayTag InputTag)
{
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FAuraGameplayTags::Get().Player_Block_InputHeld)) return;
	
	if (!InputTag.MatchesTagExact(FAuraGameplayTags::Get().Input_LMB))
	{
		if (GetAuraASC())
		{
			GetAuraASC()->AbilityInputHeld(InputTag);
		}
		return;
	}

	if (TargetingStatus == TargetingEnemy || bShiftKeyDown)
	{
		if (GetAuraASC())
		{
			GetAuraASC()->AbilityInputHeld(InputTag);
		}
	}

	else
	{
		FollowTime += GetWorld()->GetDeltaSeconds();
		if (CursorHit.bBlockingHit)
		{
			CachedDestination = CursorHit.ImpactPoint;
		}
		if (APawn* ControlledPawn = GetPawn())
		{
			const FVector WorldDirection = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
			ControlledPawn->AddMovementInput(WorldDirection);
		}
	}
}

UAuraAbilitySystemComponent* AAuraPlayerController::GetAuraASC()
{
	if (!AuraASC)
	{
		AuraASC = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
	}
	return AuraASC;
}

void AAuraPlayerController::ShowDamageNumber_Implementation(const float Damage, ACharacter* TargetCharacter, const bool bIsBlocked, const bool bIsCritical)
{
	if (IsValid(TargetCharacter) && DamageTextComponentClass && IsLocalController())
	{
		UDamageTextComponent* DamageTextComponent = NewObject<UDamageTextComponent>(TargetCharacter, DamageTextComponentClass);
		DamageTextComponent->RegisterComponent();
		DamageTextComponent->AttachToComponent(TargetCharacter->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		DamageTextComponent->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		DamageTextComponent->SetDamageText(Damage, bIsBlocked, bIsCritical);
	}
}

void AAuraPlayerController::ShowMagicCircle()
{
	if (!IsValid(MagicCircle))
	{
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(CursorHit.ImpactPoint);
		SpawnTransform.SetRotation(FRotator::ZeroRotator.Quaternion());
		MagicCircle = GetWorld()->SpawnActorDeferred<AMagicCircle>(MagicCircleClass, SpawnTransform,this,nullptr);
		
		// MagicCircle = GetWorld()->SpawnActor<AMagicCircle>(MagicCircleClass);		
		if (const FGameplayAbilitySpec* Spec = GetAuraASC()->GetSpecFromAbilityTag(FAuraGameplayTags::Get().Abilities_Arcane_ArcaneShards))
		{
			MagicCircle->SetAbilityLevel(Spec->Level);
		}
		else
		{
			MagicCircle->SetAbilityLevel(1);
		}
		
		MagicCircle->FinishSpawning(SpawnTransform);		
		bShowMouseCursor = false;
	}
}

void AAuraPlayerController::HideMagicCircle()
{
	if (IsValid(MagicCircle))
	{
		MagicCircle->Destroy();
		bShowMouseCursor = true;
	}
}

void AAuraPlayerController::SetMagicCircleMaterial(UMaterialInterface* MagicCircleMaterial)
{
	if (!MagicCircleMaterial) return;

	if (MagicCircle)
	{
		MagicCircle->SetDecalMaterial(MagicCircleMaterial);
	}
	else if (MagicCircleClass)
	{
		Cast<AMagicCircle>(MagicCircleClass->ClassDefaultObject)->SetDecalMaterial(MagicCircleMaterial);
	}
}
