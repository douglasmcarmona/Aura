// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PlayerInterface.generated.h"

struct FAuraAbilityInfo;

UINTERFACE(MinimalAPI, BlueprintType)
class UPlayerInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface to be implemented by the player character class to provide player-specific functionality required
 * throughout the game (and to eliminate direct dependency on said class).  
 */
class AURA_API IPlayerInterface
{
	GENERATED_BODY()
	
public:
	/**
	 * Increment player's total experience points
	 * @param InXP the amount of xp to be added to the pool
	 */
	UFUNCTION(BlueprintNativeEvent)
	void AddToXP(int32 InXP);

	/**
	 * Increment player level
	 * @param InLevel the number of levels to gain
	 */
	UFUNCTION(BlueprintNativeEvent)
	void AddToLevel(int32 InLevel);

	/**
	 * Increment attribute points
	 * @param InAttributePoints the number of attribute points to gain
	 */
	UFUNCTION(BlueprintNativeEvent)
	void AddToAttributePoints(int32 InAttributePoints);

	/**
	 * Increment spell points
	 * @param InSpellPoints the number of spell points to gain
	 */
	UFUNCTION(BlueprintNativeEvent)
	void AddToSpellPoints(int32 InSpellPoints);

	/**
	 * Gets player's experience points
	 * @return the current amount of XP the player has acquired so far
	 */
	UFUNCTION(BlueprintNativeEvent)
	int32 GetXP() const;

	/**
	 * Gets player's attribute points
	 * @return current number of attribute points
	 */
	UFUNCTION(BlueprintNativeEvent)
	int32 GetAttributePoints();

	/**
	 * Gets player's spell points
	 * @return current number of attribute points
	 */
	UFUNCTION(BlueprintNativeEvent)
	int32 GetSpellPoints();

	/**
	 * Gets AttributePointsReward value
	 * @param Level the player's level
	 * @return the number of attribute points the player earns when reaching the given level
	 */
	UFUNCTION(BlueprintNativeEvent)
	int32 GetAttributePointsRewardForLevel(int32 Level) const;

	/**
	 * Gets SpellPointsReward value
	 * @param Level the player's level
	 * @return the number of spell points the player earns when reaching the given level
	 */
	UFUNCTION(BlueprintNativeEvent)
	int32 GetSpellPointsRewardForLevel(int32 Level) const;

	/**
	 * Finds out what level the player should be at when they have a given amount of XP
	 * @param Level
	 * @return 
	 */
	//TODO: review implementation - the parameter should be XP
	UFUNCTION(BlueprintNativeEvent)
	int32 FindLevelForXP(int32 Level) const;

	/**
	 * Handles everything that should happen when the player levels up, such as
	 * - Health, mana, resilience and vigor increase
	 * - spell and attribute points reward
	 * - visual feedback notification
	 */
	UFUNCTION(BlueprintNativeEvent)
	void LevelUp();

	/**
	 * Shows the magic circle (decal to be used to indicate a spell's area of effect, given that said spell is of that type)
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ShowMagicCircle();

	/*
	 * Hides the magic circle
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void HideMagicCircle();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SetMagicCircleMaterial(UMaterialInterface* InMagicCircleMaterial);

	/**
	 * Handles game progress saving
	 * @param CheckpointTag the native FName tag that identifies the last reached checkpoint, so that the player
	 * can be spawned at that checkpoint when the game loads up after restart
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SaveProgress(const FName& CheckpointTag);
};
