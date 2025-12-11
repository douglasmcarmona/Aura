// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Data/CharacterRoleInfo.h"
#include "Engine/TargetPoint.h"
#include "AuraEnemySpawnPoint.generated.h"

class AAuraEnemy;

/**
 * Represents an enemy spawning point to be placed in the world. Properly sets the enemies' basic features when doing so.
 */
UCLASS()
class AURA_API AAuraEnemySpawnPoint : public ATargetPoint
{
	GENERATED_BODY()

public:
	/**
	 * Perform enemy setup and spawning at the location of this point
	 */
	UFUNCTION(BlueprintCallable)
	void SpawnEnemy() const;

	/** The type of enemies this class will spawn */	 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Class")
	TSubclassOf<AAuraEnemy> EnemyClass;

	/** Enemies this point spawns will be at this level */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Class")
	int32 EnemyLevel = 1;	
};
