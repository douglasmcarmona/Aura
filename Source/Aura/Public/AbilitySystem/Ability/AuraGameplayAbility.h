// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AuraGameplayAbility.generated.h"

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActiveStatusChanged, bool, bIsActive);

class USpawnedActorTracker;
/**
 * Base class for all abilities available to the characters
 */
UCLASS()
class AURA_API UAuraGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UAuraGameplayAbility();

	// GameplayAbility override
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;	
	
	/**
	 * Gets a textual explanation describing how the ability works. 
	 * @param Level The level the ability is currently at
	 * @param AbilitySystemComponent The AbilitySystemComponent at the given context
	 * @return Formatted description text. Intended to be shown on the SpellMenu widget
	 */
	UFUNCTION(BlueprintNativeEvent)
	FString GetDescription(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent);

	/**
	 * Gets a textual explanation describing how the ability will work at the next level
	 * @param Level The level the ability will be at
	 * * @param AbilitySystemComponent The AbilitySystemComponent at the given context
	 * @return Formatted description text. Intended to be shown on the SpellMenu widget
	 */
	UFUNCTION(BlueprintNativeEvent)
	FString GetNextLevelDescription(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent);

	/**
	 * Handy function to get the header section of the formatted description text at the ability's current level.
	 * The header contains:
	 * - The ability's name
	 * - Its mana cost at current level
	 * - Its original cooldown time
	 * @param AbilityName The ability's name. Used as the description text title
	 * @param Level The level the ability is currently at
	 * @param AbilitySystemComponent The AbilitySystemComponent that provides context to the ability
	 * @return The formatted text shown at the beginning of the description
	 */
	UFUNCTION(BlueprintCallable)
	FString GetHeaderText(const FString& AbilityName, const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) const;

	/**
	 * Handy function to get the header section of the formatted description text at the ability's next level.
	 * @param Level The next level the ability will be at
	 * @param AbilitySystemComponent The AbilitySystemComponent that provides context to the ability
	 * @return The formatted text shown at the beginning of the next level description
	 */
	UFUNCTION(BlueprintCallable)
	FString GetNextLevelHeaderText(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) const;

	/**
	 * Handy function to get the formatted text that says the ability's current level
	 * @param Level The ability's current level
	 * @return Formatted text with the ability's level
	 */
	UFUNCTION(BlueprintCallable)
	FString GetLevelText(const int32 Level) const;

	/**
	 * Gets the ability's mana cost
	 * @param Level The ability's current level
	 * @param AbilitySystemComponent The AbilitySystemComponent that provides context to the ability
	 * @return The ability's mana cost
	 */
	UFUNCTION(BlueprintPure)
	float GetManaCost(float Level, UAbilitySystemComponent* AbilitySystemComponent) const;

	/**
	 * Gets the ability's cooldown time 
	 * @return The ability's cooldown 
	 */
	UFUNCTION(BlueprintPure)
	float GetCooldown() const;

	/**
	 * Native implementation of GetDescription function
	 * @param Level Ability's current level
	 * @param  AbilitySystemComponent The AbilitySystemComponent that provides context to the ability
	 * @return Description text
	 */
	virtual FString GetDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent);

	/**
	 * Native implementation of GetNextLevelDescription function
	 * @param Level Ability's next level
	 * @param AbilitySystemComponent The AbilitySystemComponent that provides context to the ability
	 * @return Next level description text
	 */
	virtual FString GetNextLevelDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent);

	/**
	 * Gets the default text to be shown when the ability is in the Locked status (not available to the player)
	 * @param Level The level at which the ability will be available
	 * @return Formatted text that says the level required to make the ability available
	 */
	static FString GetLockedDescription(const int32 Level);
	
	/**
	 * GameplayTag which identifies what input the ability is assigned to, in case it's given to the player at startup
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	FGameplayTag StartupInputTag;

protected:
	/**
	 * Checks if the ability is active
	 * @return True if the ability is active. False otherwise
	 */
	UFUNCTION(BlueprintPure)
	bool IsAbilityActive() const;

	/**
	 * Initialize the SpawnedActorTracker. To take advantage of the tracker's functionality, this function MUST be called
	 * somewhere in the ability's blueprint.
	 *
	 * WARNING: when properly called, this function handles the ability's ending automatically
	 */
	UFUNCTION(BlueprintCallable, Category="AuraGameplayAbility|SpawnedActorTracker")
	void StartupSpawnedActorTracker();

	/**
	 * Checks if there's a spawned valid actor in the world being tracked
	 * @return True if there's a valid actor. False otherwise
	 */
	UFUNCTION(BlueprintCallable)
	bool IsTrackingSpawnedActor() const;

	/**
	 * Gets the spawned actor currently tracked by the ability
	 * @return The spawned actor being tracked 
	 */
	UFUNCTION(BlueprintCallable)
	AActor* GetTrackedActor() const;

	/* Stores the costs of each ability available to the player */
	UPROPERTY(EditDefaultsOnly, Category = "Costs")
	TObjectPtr<UCurveTable> AbilityCostCurveTable;

	/* When true, this indicates that the actor this ability spawns should be tracked so that it can end itself when that actor is destroyed.
	 * Consequentially, there can be only 1 instance of said actor in the world per AvatarActor (player) */
	UPROPERTY(EditDefaultsOnly, Category="AuraGameplayAbility|SpawnedActorTracker")
	bool bSpawnedActorDestroyedEndsAbility = false;

	/* The class of the spawned actor this ability will track, if it's set to do so */
	UPROPERTY(EditDefaultsOnly, Category="AuraGameplayAbility|SpawnedActorTracker", meta=(EditCondition="bSpawnedActorDestroyedEndsAbility", EditConditionHides))
	TSubclassOf<AActor> SpawnedActorClass;

private:
	/* Holds the reference to the Tracker utility */
	UPROPERTY()
	TObjectPtr<USpawnedActorTracker> SpawnedActorTracker;
};
