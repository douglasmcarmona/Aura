// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/Projectiles/AuraFirebolt.h"

#include "AbilitySystemComponent.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "Actor/AuraProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Interaction/CombatInterface.h"

FString UAuraFirebolt::GetDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	FString Description = GetHeaderText(FString("Firebolt"), Level, AbilitySystemComponent);
	Description += FString::Printf(TEXT(
	"<Default>Launches %s of fire, exploding on impact and dealing</> %s <Default> with a chance to burn.</>\n\n"
	"<Default>Projectiles have a greater chance to hit targets at long distances</>"),
	*(Level > 1 ? FString::Printf(TEXT("%d bolts"), FMath::Min(Level, 5)) : FString("a bolt")),
	*GetDamageText(Level, AbilitySystemComponent));
	return Description += GetLevelText(Level);
}

FString UAuraFirebolt::GetNextLevelDescription_Implementation(const int32 Level,
	UAbilitySystemComponent* AbilitySystemComponent)
{
	FString Description = GetNextLevelHeaderText(Level, AbilitySystemComponent);
	Description += FString::Printf(TEXT(
	"<Default>Launches %d bolts of fire, exploding on impact and dealing</> %s <Default> with a chance to burn.</>\n\n"
	"<Default>Projectiles have a greater chance to hit targets at long distances</>"),
	FMath::Min(Level, 5),
	*GetDamageText(Level, AbilitySystemComponent));
	return Description;
}

void UAuraFirebolt::SpawnBolts(const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, bool bOverridePitch, float PitchOverride, AActor* HomingTarget)
{
	if (!GetAvatarActorFromActorInfo()->HasAuthority()) return;	
	FTransform SpawnTransform;
	const FVector WeaponTipLocation = ICombatInterface::Execute_GetCombatSocketLocation(GetAvatarActorFromActorInfo(), SocketTag);
	FRotator Rotation = (ProjectileTargetLocation - WeaponTipLocation).Rotation();
	Rotation.Pitch = bOverridePitch ? Rotation.Pitch + PitchOverride : Rotation.Pitch;

	const FVector Forward = Rotation.Vector();
	const int32 NumProjectiles = FMath::Min(GetAbilityLevel(), MaxNumProjectiles);
	
	const TArray<FRotator> Rotations = UAuraAbilitySystemFunctionLibrary::GetEvenlySpacedRotators(Forward, FVector::UpVector, NumProjectiles, ProjectileSpread); 

	for (const FRotator& Rot : Rotations)
	{
		SpawnTransform.SetLocation(WeaponTipLocation);
		SpawnTransform.SetRotation(Rot.Quaternion());
		AAuraProjectile* Projectile = GetWorld()->SpawnActorDeferred<AAuraProjectile>(
			ProjectileClass,
			SpawnTransform,
			GetOwningActorFromActorInfo(),
			Cast<APawn>(GetAvatarActorFromActorInfo()),
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn
		);
		Projectile->DamageParams = MakeDamageEffectParamsFromClassDefaults();
		Projectile->DamageParams.CriticalDamageFactor = CriticalDamageFactor;
		
		if (HomingTarget && HomingTarget->Implements<UCombatInterface>())
		{
			Projectile->ProjectileMovement->HomingTargetComponent = HomingTarget->GetRootComponent();
		}
		else
		{
			Projectile->HomingTargetSceneComponent = NewObject<USceneComponent>(USceneComponent::StaticClass());
			Projectile->HomingTargetSceneComponent->SetWorldLocation(ProjectileTargetLocation);
			Projectile->ProjectileMovement->HomingTargetComponent = Projectile->HomingTargetSceneComponent;
		}

		Projectile->ProjectileMovement->HomingAccelerationMagnitude = FMath::FRandRange(MinHomingAcceleration, MaxHomingAcceleration);
		Projectile->ProjectileMovement->bIsHomingProjectile = bLaunchHomingProjectiles;
		Projectile->FinishSpawning(SpawnTransform);
	}	
}
