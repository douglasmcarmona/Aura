// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/AuraGameplayAbility.h"
#include "AuraSummonAbility.generated.h"

/**
 * Ability capable of summoning (spawning) minions which helps the user when attacking enemies.
 * The native implementation handles initial setup needed to spawn the minions
 */
UCLASS()
class AURA_API UAuraSummonAbility : public UAuraGameplayAbility
{
	GENERATED_BODY()
	
public:
	/**
	 * Defines the locations at which the minions will be summoned
	 * @return An array of locations indicating where the minions will be spawned at 
	 */
	UFUNCTION(BlueprintPure, BlueprintCallable)
	TArray<FVector> GetSpawnLocations();

	/** Users of this ability can only have up to this number of minions alive at the same time */	
	int32 MaxMinionCount = 0;

	/** Number of current living minions */
	int32 MinionCount = 0;

	/** Angle in degrees of an arc representing a spread at which minions can be spawned in front of the ability user */
	float SpawnSpreadAngle = 90.f;

	/** Available types of minions to be summoned */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Summoning")
	TArray<TSubclassOf<APawn>> MinionClasses;

	/** Minions will be spawned at least this distance away from the ability user */	 
	UPROPERTY(EditDefaultsOnly, Category = "Summoning")
	float MinSpawnDistance = 50.f;

	/** Minions can be spawned up to this distance away from the ability user */
	UPROPERTY(EditDefaultsOnly, Category = "Summoning")
	float MaxSpawnDistance = 250.f;		

private:
	/**
	 * Scales the values of the summoning setup variables by the ability user level
	 */
	void GetSummonSettings();

};
