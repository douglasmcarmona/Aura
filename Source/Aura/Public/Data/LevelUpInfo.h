// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LevelUpInfo.generated.h"

/**
 * Represents the data related to a level the player can be at in the game
 */
USTRUCT(BlueprintType)
struct FAuraLevelUpInfo
{
	GENERATED_BODY()

	/** The amount of XP points required to reach the level */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 LevelUpRequirement = 0;

	/** The amount of attribute points granted to the player when they reach this level. Used when upgrading attributes */	 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 AttributePointsReward = 1;

	/** The amount of spell points granted to the player when they reach this level. Used when upgrading/unlocking spells */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 SpellPointsReward = 1;	
};

/**
 * DataAsset containing data regarding the levels the player reaches throughout the progress of the game. Used to properly
 * perform the level up mechanic.
 */
UCLASS()
class AURA_API ULevelUpInfo : public UDataAsset
{
	GENERATED_BODY()

public:
	/**
	 * Finds out the level the player should be at when they have a given amount of XP points
	 * @param XP The current XP points the player has
	 * @return The level at which the player should be
	 */
	int32 FindLevelForXP(float XP) const;

	/** Aggregates the level data for all levels */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FAuraLevelUpInfo> LevelInformation;	
};
