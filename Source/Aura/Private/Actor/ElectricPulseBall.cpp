// Gameplay Ability System Course - Aura

#include "Actor/ElectricPulseBall.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AuraGameplayTags.h"
#include "GameplayCueManager.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "Components/AudioComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AElectricPulseBall::AElectricPulseBall()
{
	ElectricBallNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("ElectricBall");
	ElectricBallNiagaraComponent->SetupAttachment(GetRootComponent());

	ProjectileMovement->bIsHomingProjectile = true;
	
	// we set this to a huge value to have no drifts when changing the ball's direction. Otherwise, it could behave in such
	// a way that can be frustrating
	ProjectileMovement->HomingAccelerationMagnitude = 1000000.f;	
}

void AElectricPulseBall::BeginPlay()
{
	Super::BeginPlay();	
	// Since the electric ball will deal damage with the lightning bolts, we do not want to handle overlap events in this case
	Sphere->SetGenerateOverlapEvents(false);
	Sphere->OnComponentBeginOverlap.RemoveAll(this);

	if (LoopingSoundAsset)
	{
		LoopingSound = UGameplayStatics::SpawnSoundAttached(LoopingSoundAsset, GetRootComponent());
	}	
	StartCauseDamage();	
}

void AElectricPulseBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GetDirectionToHomingTarget().Length() <= 10.f)
	{
		ServerStopMovement();
	}
}

void AElectricPulseBall::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AElectricPulseBall, EndLocationActor);
	DOREPLIFETIME(AElectricPulseBall, Velocity);
	DOREPLIFETIME(AElectricPulseBall, bIsHomingProjectile);
}

void AElectricPulseBall::OnRep_EndLocationActor() const
{	
	ProjectileMovement->HomingTargetComponent = EndLocationActor->GetRootComponent();
}

void AElectricPulseBall::PlayEffects()
{
	if (DestroyedVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, DestroyedVFX, GetActorLocation());
	}
	if (LoopingSound)
	{
		// The LoopingSound is not directly attached to the projectile actor so it can properly fade out when the ball is killed.
		// This is what triggers the fade out
		LoopingSound->SetTriggerParameter(FName("Destroyed"));		
	}
}

void AElectricPulseBall::SetMaxEffectDistance(const float InMaxEffectDistance)
{
	MaxEffectDistance = InMaxEffectDistance;
}

void AElectricPulseBall::SetDamageDeltaTime(const float InDamageDeltaTime)
{
	DamageDeltaTime = InDamageDeltaTime;
}

void AElectricPulseBall::MulticastSpawnElectricPulses_Implementation(const TArray<AActor*>& PulseTargets)
{
	for (AActor* PulseTarget : PulseTargets)
	{
		if (UAuraAbilitySystemFunctionLibrary::AreNotFriends(PulseTarget, GetOwner()))
		{
			FGameplayCueParameters CueParams;
			CueParams.EffectCauser = this;
			CueParams.SourceObject = PulseTarget;
			UGameplayCueManager::ExecuteGameplayCue_NonReplicated(GetOwner(), FAuraGameplayTags::Get().GameplayCues_ElectricPulse, CueParams);			
		}
	}
}

void AElectricPulseBall::UpdateHomingTarget(AActor* HomingTarget)
{
	EndLocationActor = HomingTarget;
	ProjectileMovement->HomingTargetComponent = EndLocationActor->GetRootComponent();
	ServerStartMovement();
}

void AElectricPulseBall::ServerStartMovement_Implementation()
{
	const FVector Direction = GetDirectionToHomingTarget();
	if (Direction.Equals(GetActorLocation(), 5.f)) return;

	SetVelocity(Direction.GetSafeNormal() * ProjectileMovement->InitialSpeed);
	SetIsHomingProjectile(true);
	SetActorTickEnabled(true);
}

void AElectricPulseBall::ServerStopMovement_Implementation()
{
	ProjectileMovement->StopMovementImmediately();
	
	SetVelocity(FVector::ZeroVector);
	SetIsHomingProjectile(false);	
	SetActorTickEnabled(false);
}

void AElectricPulseBall::Destroyed()
{	
	GetWorldTimerManager().ClearTimer(DamageTimerHandle);
	PlayEffects();
	OnElectricPulseBallDestroyed.Broadcast();
	Super::Destroyed();
}

void AElectricPulseBall::StartCauseDamage()
{
	CauseDamage();
	FTimerDelegate DamageTimerDelegate;
	DamageTimerDelegate.BindUObject(this, &ThisClass::CauseDamage);
	GetWorldTimerManager().SetTimer(DamageTimerHandle, DamageTimerDelegate, DamageDeltaTime, true);
}

void AElectricPulseBall::CauseDamage()
{
	if (!HasAuthority()) return;
	
	TArray<AActor*> DamagedActors;
	TArray<AActor*> IgnoredActors;
	IgnoredActors.Add(GetOwner());
	UAuraAbilitySystemFunctionLibrary::GetAllLivePlayersWithinRadius(
		this,
		DamagedActors,
		IgnoredActors,
		MaxEffectDistance,
		GetActorLocation());

	if (DamagedActors.IsEmpty()) return;

	for (AActor* DamagedActor : DamagedActors)
	{
		if (UAuraAbilitySystemFunctionLibrary::AreNotFriends(DamagedActor, GetOwner()))
		{			
			DamageParams.TargetAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(
				DamagedActor);
			UAuraAbilitySystemFunctionLibrary::ApplyDamageEffect(DamageParams);
		}
	}
	
	MulticastSpawnElectricPulses(DamagedActors);	
}

FVector AElectricPulseBall::GetDirectionToHomingTarget() const
{
	if (ProjectileMovement->HomingTargetComponent.IsValid())
	{
		return ProjectileMovement->HomingTargetComponent.Get()->GetComponentLocation() - GetActorLocation();
	}
	return GetActorLocation();
}

void AElectricPulseBall::SetVelocity(const FVector& InVelocity)
{
	Velocity = InVelocity;
	ProjectileMovement->Velocity = Velocity;
	ElectricBallNiagaraComponent->SetVariableFloat(FName("TrailParticlesMinSpeed"), Velocity.Length());
	ElectricBallNiagaraComponent->SetVariableFloat(FName("TrailParticlesMaxSpeed"), Velocity.Length() * 1.25f);	
}

void AElectricPulseBall::SetIsHomingProjectile(const bool InIsHomingProjectile)
{
	bIsHomingProjectile = InIsHomingProjectile;
	ProjectileMovement->bIsHomingProjectile = bIsHomingProjectile;
}

void AElectricPulseBall::OnRep_Velocity() const
{
	ProjectileMovement->Velocity = Velocity;
	ElectricBallNiagaraComponent->SetVariableFloat(FName("TrailParticlesMinSpeed"), Velocity.Length());
	ElectricBallNiagaraComponent->SetVariableFloat(FName("TrailParticlesMaxSpeed"), Velocity.Length() * 1.25f);
}

void AElectricPulseBall::OnRep_IsHomingProjectile() const
{
	ProjectileMovement->bIsHomingProjectile = bIsHomingProjectile;
}
