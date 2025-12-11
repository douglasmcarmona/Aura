// Gameplay Ability System Course - Aura

#include "AbilitySystem/Ability/Projectiles/AuraProjectileSpell.h"
#include "Interaction/CombatInterface.h"
#include "Actor/AuraProjectile.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AuraGameplayTags.h"

AAuraProjectile* UAuraProjectileSpell::SpawnProjectile(const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, const bool bOverridePitch, const float PitchOverride)
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor->HasAuthority()) return nullptr;

	FTransform SpawnTransform;
	const FVector WeaponTipLocation = ICombatInterface::Execute_GetCombatSocketLocation(AvatarActor, SocketTag);
	FRotator Rotation = (ProjectileTargetLocation - WeaponTipLocation).Rotation();
	Rotation.Pitch = bOverridePitch ? Rotation.Pitch + PitchOverride : Rotation.Pitch;

	SpawnTransform.SetLocation(WeaponTipLocation);
	SpawnTransform.SetRotation(Rotation.Quaternion());

	AAuraProjectile* Projectile = GetWorld()->SpawnActorDeferred<AAuraProjectile>(
		ProjectileClass,
		SpawnTransform,
		GetOwningActorFromActorInfo(),
		Cast<APawn>(GetAvatarActorFromActorInfo()),
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn
	);	

	Projectile->DamageParams = MakeDamageEffectParamsFromClassDefaults();	
	SetAdditionalProjectileValues(Projectile);
	Projectile->FinishSpawning(SpawnTransform);
	return Projectile;
}
