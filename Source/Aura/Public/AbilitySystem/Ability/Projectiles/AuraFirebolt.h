// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/Projectiles/AuraProjectileSpell.h"
#include "AuraFirebolt.generated.h"

/**
 * A more specific projectile spell, capable of firing homing projectiles at enemies
 */
UCLASS()
class AURA_API UAuraFirebolt : public UAuraProjectileSpell
{
	GENERATED_BODY()

public:
	virtual FString GetDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) override;
	virtual FString GetNextLevelDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) override;

	
	/**
	 * An enhanced version of the SpawnProjectile function. Capable of firing multiple projectiles and giving them the homing feature 
	 * @param ProjectileTargetLocation The target location to be hit by the projectiles (the mouse cursor location)
	 * @param SocketTag GameplayTag which identifies a TaggedSocket. The socket represents the location at which the projectiles should be spawned
	 * @param bOverridePitch Indicates if the projectiles will be spawned with an overriden pitch. This results in an arc motion towards the target
	 * @param PitchOverride The angle to aim the projectile at. Upwards (positive value) or downwards (negative value) 
	 * @param HomingTarget The projectiles' target. Used as a reference to correct their direction 
	 */
	UFUNCTION(BlueprintCallable)
	void SpawnBolts(const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, bool bOverridePitch, float PitchOverride, AActor* HomingTarget);

protected:
	/** The spell can spawn up to this number of projectiles */
	UPROPERTY(EditDefaultsOnly, Category="Firebolt")
	int32 MaxNumProjectiles = 5;

	/** The angle of the arc the projectiles will be spread around upon spawning */
	UPROPERTY(EditDefaultsOnly, Category="Firebolt")
	float ProjectileSpread = 90;

	/** If set to home in, this is the minimum reference value used to update the projectiles' direction
	 * while getting close to their target */
	UPROPERTY(EditDefaultsOnly, Category="Firebolt")
	float MinHomingAcceleration = 1600.f;

	/** If set to home in, this is the maximum reference value used to update the projectiles' direction
	 * while getting close to their target */
	UPROPERTY(EditDefaultsOnly, Category="Firebolt")
	float MaxHomingAcceleration = 3200.f;

	/** True if the projectiles home in to the target. False otherwise */
	UPROPERTY(EditDefaultsOnly, Category="Firebolt")
	bool bLaunchHomingProjectiles = true;
};
