// Gameplay Ability System Course - Aura

#include "Character/AuraCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/AuraPlayerState.h"
#include "AbilitySystemComponent.h"
#include "AuraGameplayTags.h"
#include "UI/HUD/AuraHUD.h"
#include "Player/AuraPlayerController.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "NiagaraComponent.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "AbilitySystem/Ability/Debuff/DebuffNiagaraComponent.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Data/LevelUpInfo.h"
#include "Game/AuraGameModeBase.h"
#include "Game/LoadScreenSaveGame.h"
#include "Kismet/GameplayStatics.h"

AAuraCharacter::AAuraCharacter()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = 750.f;
	SpringArm->SetRelativeRotation(FRotator(-45.f, 0.f, 0.f));
	SpringArm->SetUsingAbsoluteRotation(true);
	SpringArm->bDoCollisionTest = false;

	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);
	Camera->bUsePawnControlRotation = false;

	LevelUpNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(FName("LevelUpEffect"));
	LevelUpNiagaraComponent->SetupAttachment(GetRootComponent());
	LevelUpNiagaraComponent->bAutoActivate = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 400.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	bUseControllerRotationRoll = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;

	CharacterRole = ECharacterRole::Elementalist;
}

void AAuraCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitAbilitySystemComponentActorInfo();
	LoadProgress();
	AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(this));
	if (AuraGameMode)
	{
		AuraGameMode->LoadWorldState(GetWorld());		
	}
	GetWorldTimerManager().ClearTimer(DeathTimer);
}

void AAuraCharacter::InitAbilitySystemComponentActorInfo()
{
	GET_AURA_PLAYER_STATE_CHECKED
	AuraPlayerState->SetXP(0);
	AuraPlayerState->SetLevel(1);
	AuraPlayerState->SetAttributePoints(0);
	AuraPlayerState->SetSpellPoints(0);
	AbilitySystemComponent = AuraPlayerState->GetAbilitySystemComponent();
	OnASCRegistered.Broadcast(AbilitySystemComponent);
	AbilitySystemComponent->RegisterGameplayTagEvent(FAuraGameplayTags::Get().Debuff_Stun, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AAuraCharacter::OnStunTagChanged);
	AttributeSet = AuraPlayerState->GetAttributeSet();
	AbilitySystemComponent->InitAbilityActorInfo(AuraPlayerState, this);
	Cast<UAuraAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();

	if (AAuraPlayerController* PlayerController = Cast<AAuraPlayerController>(GetController()))
	{	
		if (AAuraHUD* AuraHUD = Cast<AAuraHUD>(PlayerController->GetHUD()))
		{
			AuraHUD->InitOverlay(PlayerController, AuraPlayerState, AbilitySystemComponent, AttributeSet);
		}
	}
}

void AAuraCharacter::InitializeDefaultAttributes() const
{
	ApplyEffectToSelf(DefaultPrimaryAttributesEffectClass, 1.f);
	ApplyEffectToSelf(DefaultSecondaryAttributesEffectClass, 1.f);

	const UAuraAttributeSet* AuraAttributeSet = Cast<UAuraAttributeSet>(AttributeSet);
	check(AuraAttributeSet);

	if (AuraAttributeSet->GetMaxHealth() > 0 && AuraAttributeSet->GetMaxMana() > 0)
	{
		ApplyEffectToSelf(DefaultVitalAttributesEffectClass, 1.f);
	}
}

void AAuraCharacter::LoadProgress() const
{
	const AAuraGameModeBase* AuraGameMode = CastChecked<AAuraGameModeBase>(UGameplayStatics::GetGameMode(this));
	const ULoadScreenSaveGame* SaveData = AuraGameMode->RetrieveInGameSaveData();
	
	if (SaveData->bFirstTimeLoadIn)
	{
		InitializeDefaultAttributes();
		AddStartupAbilities();
	}
	else
	{
		GET_AURA_PLAYER_STATE_CHECKED
		AuraPlayerState->SetLevel(SaveData->PlayerLevel);
		AuraPlayerState->SetXP(SaveData->XP);
		AuraPlayerState->SetAttributePoints(SaveData->AttributePoints);
		AuraPlayerState->SetSpellPoints(SaveData->SpellPoints);
		UAuraAbilitySystemFunctionLibrary::InitializeDefaultAttributesFromSaveData(this, GetAbilitySystemComponent(), SaveData);

		if (UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(GetAbilitySystemComponent()))
		{
			AuraASC->AddCharacterAbilitiesFromSaveData(SaveData);
		}
	}	
}

void AAuraCharacter::Die(const FVector& DeathImpulse)
{
	Super::Die(DeathImpulse);	
	
	FTimerDelegate DeathTimerDelegate;
	DeathTimerDelegate.BindLambda([this](){
		AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(this));
		if (AuraGameMode)
		{
			AuraGameMode->PlayerDied(this);
		}
	});
	GetWorldTimerManager().SetTimer(DeathTimer, DeathTimerDelegate, DeathTime, false);
	Camera->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);	
}

void AAuraCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilitySystemComponentActorInfo();
}

int32 AAuraCharacter::GetCharacterLevel_Implementation() const
{
	GET_AURA_PLAYER_STATE_CHECKED
	return AuraPlayerState->GetPlayerLevel();	
}

int32 AAuraCharacter::GetXP_Implementation() const
{
	GET_AURA_PLAYER_STATE_CHECKED
	return AuraPlayerState->GetXP();
}

int32 AAuraCharacter::GetAttributePointsRewardForLevel_Implementation(int32 Level) const
{
	GET_AURA_PLAYER_STATE_CHECKED
	return AuraPlayerState->LevelUpInfo->LevelInformation[Level-1].AttributePointsReward;
}

int32 AAuraCharacter::GetSpellPointsRewardForLevel_Implementation(int32 Level) const
{
	GET_AURA_PLAYER_STATE_CHECKED
	return AuraPlayerState->LevelUpInfo->LevelInformation[Level-1].SpellPointsReward;
}

void AAuraCharacter::AddToLevel_Implementation(int32 InLevel)
{
	GET_AURA_PLAYER_STATE_CHECKED	
	AuraPlayerState->AddToLevel(InLevel);

	if (UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		AuraASC->UpdateAbilityStatuses(AuraPlayerState->GetPlayerLevel());
	}
}

void AAuraCharacter::AddToAttributePoints_Implementation(int32 InAttributePoints)
{
	GET_AURA_PLAYER_STATE_CHECKED
	AuraPlayerState->AddToAttributePoints(InAttributePoints);
}

void AAuraCharacter::AddToSpellPoints_Implementation(int32 InSpellPoints)
{
	GET_AURA_PLAYER_STATE_CHECKED
	AuraPlayerState->AddToSpellPoints(InSpellPoints);
}

void AAuraCharacter::AddToXP_Implementation(int32 InXP)
{
	GET_AURA_PLAYER_STATE_CHECKED
	AuraPlayerState->AddToXP(InXP);
}

void AAuraCharacter::LevelUp_Implementation()
{	
	MulticastLevelUpEffect();
}

int32 AAuraCharacter::FindLevelForXP_Implementation(int32 Level) const
{
	GET_AURA_PLAYER_STATE_CHECKED
	return AuraPlayerState->LevelUpInfo->FindLevelForXP(Level);
}

int32 AAuraCharacter::GetAttributePoints_Implementation()
{
	GET_AURA_PLAYER_STATE_CHECKED
	return AuraPlayerState->GetAttributePoints();
}

int32 AAuraCharacter::GetSpellPoints_Implementation()
{
	GET_AURA_PLAYER_STATE_CHECKED
	return AuraPlayerState->GetSpellPoints();
}

void AAuraCharacter::ShowMagicCircle_Implementation()
{
	if (!IsLocallyControlled()) return;

	if (AAuraPlayerController* AuraController = Cast<AAuraPlayerController>(GetController()))
	{
		AuraController->ShowMagicCircle();
	}
}

void AAuraCharacter::HideMagicCircle_Implementation()
{
	if (!IsLocallyControlled()) return;

	if (AAuraPlayerController* AuraController = Cast<AAuraPlayerController>(GetController()))
	{
		AuraController->HideMagicCircle();
	}
}

void AAuraCharacter::SetMagicCircleMaterial_Implementation(UMaterialInterface* InMagicCircleMaterial)
{
	if (AAuraPlayerController* AuraController = Cast<AAuraPlayerController>(GetController()))
	{
		AuraController->SetMagicCircleMaterial(InMagicCircleMaterial);	
	}
}

void AAuraCharacter::SaveProgress_Implementation(const FName& CheckpointTag)
{
	if (!HasAuthority()) return;
	
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(this));
	GET_AURA_PLAYER_STATE_CHECKED
	ULoadScreenSaveGame* SaveData = AuraGameMode->RetrieveInGameSaveData();
	if (!SaveData) return;

	SaveData->PlayerStartTag = CheckpointTag;
	SaveData->PlayerLevel = AuraPlayerState->GetPlayerLevel();
	SaveData->XP = AuraPlayerState->GetXP();
	SaveData->SpellPoints = AuraPlayerState->GetSpellPoints();
	SaveData->AttributePoints = AuraPlayerState->GetAttributePoints();
	SaveData->Strength = UAuraAttributeSet::GetStrengthAttribute().GetNumericValue(GetAttributeSet());
	SaveData->Intelligence = UAuraAttributeSet::GetIntelligenceAttribute().GetNumericValue(GetAttributeSet());
	SaveData->Resilience = UAuraAttributeSet::GetResilienceAttribute().GetNumericValue(GetAttributeSet());
	SaveData->Vigor = UAuraAttributeSet::GetVigorAttribute().GetNumericValue(GetAttributeSet());
	SaveData->bFirstTimeLoadIn = false;

	UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(GetAbilitySystemComponent());
	FForEachAbility SaveAbilityDelegate;
	UAbilityInfo* AbilityInfo = UAuraAbilitySystemFunctionLibrary::GetAbilityInfo(this);
	SaveData->SavedAbilities.Empty();
	SaveAbilityDelegate.BindLambda([this, AuraASC, SaveData, AbilityInfo](const FGameplayAbilitySpec& AbilitySpec)
	{		
		const FGameplayTag& AbilityTag = AuraASC->GetAbilityTagFromSpec(AbilitySpec);
		const FAuraAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag, false);		

		FSavedAbility SavedAbility;
		SavedAbility.GameplayAbility = Info.AbilityClass;
		SavedAbility.AbilityTag = AbilityTag;
		SavedAbility.AbilityLevel = AbilitySpec.Level;
		SavedAbility.AbilitySlot = AuraASC->GetAbilityInputTagFromSpec(AbilitySpec);
		SavedAbility.AbilityStatus = AuraASC->GetAbilityStatusTagFromSpec(AbilitySpec);
		SavedAbility.AbilityType = Info.AbilityType;

		SaveData->SavedAbilities.Add(SavedAbility);
	});
	AuraASC->ForEachAbility(SaveAbilityDelegate);
	AuraGameMode->SaveInGameProgressData(SaveData);
}

void AAuraCharacter::Dissolve()
{
	TArray<UMaterialInstanceDynamic*> DissolveMaterials;
	UMaterialInstanceDynamic* DynMatInst = nullptr;
	if (IsValid(DissolveMaterialInstance))
	{
		DynMatInst = UMaterialInstanceDynamic::Create(DissolveMaterialInstance, this);
		GetMesh()->SetMaterial(0, DynMatInst);
		DissolveMaterials.Add(DynMatInst);
	}
	if (IsValid(WeaponDissolveMaterialInstance))
	{
		DynMatInst = UMaterialInstanceDynamic::Create(WeaponDissolveMaterialInstance, this);
		Weapon->SetMaterial(0, DynMatInst);
		DissolveMaterials.Add(DynMatInst);
	}
	
	if (!AdditionalDissolveMaterials.IsEmpty())
	{
		for (int32 i = 0; i < AdditionalDissolveMaterials.Num(); i++)
		{
			DynMatInst = UMaterialInstanceDynamic::Create(AdditionalDissolveMaterials[i], this);
			GetMesh()->SetMaterial(i + 1, DynMatInst);
			DissolveMaterials.Add(DynMatInst);
		}
	}
	if (!AdditionalDissolveWeaponMaterials.IsEmpty())
	{
		for (int32 i = 0; i < AdditionalDissolveWeaponMaterials.Num(); i++)
		{
			DynMatInst = UMaterialInstanceDynamic::Create(AdditionalDissolveWeaponMaterials[i], this);
			Weapon->SetMaterial(i + 1, DynMatInst);
			DissolveMaterials.Add(DynMatInst);
		}
	}
	StartDissolveEffect(DissolveMaterials);
}

void AAuraCharacter::OnRep_Stunned()
{
	Super::OnRep_Stunned();
	if (UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();
		FGameplayTagContainer BlockTags;
		BlockTags.AddTag(GameplayTags.Player_Block_CursorTrace);
		BlockTags.AddTag(GameplayTags.Player_Block_InputPressed);
		BlockTags.AddTag(GameplayTags.Player_Block_InputHeld);
		BlockTags.AddTag(GameplayTags.Player_Block_InputReleased);

		if (bIsStunned)
		{
			AuraASC->AddLooseGameplayTags(BlockTags);
			StunNiagaraComponent->Activate();
		}
		else
		{
			AuraASC->RemoveLooseGameplayTags(BlockTags);
			StunNiagaraComponent->Deactivate();
		}
	}
}

void AAuraCharacter::OnRep_IsBurning()
{
	if (bIsBurning)
		BurnNiagaraComponent->Activate();
	else
		BurnNiagaraComponent->Deactivate();
}

void AAuraCharacter::MulticastLevelUpEffect_Implementation()
{
	if (LevelUpNiagaraComponent)
	{		
		LevelUpNiagaraComponent->Activate(true);
	}
}
