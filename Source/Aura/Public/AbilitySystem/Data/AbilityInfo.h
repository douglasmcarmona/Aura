// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "AbilityInfo.generated.h"

class UGameplayAbility;

/**
 * Represents information about an ability in the game
 */
USTRUCT(BlueprintType)
struct FAuraAbilityInfo
{
	GENERATED_BODY()

	/** The GameplayTag which identifies the ability */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag AbilityTag = FGameplayTag();

	/** The GameplayTag which identifies the current input that can be used to activate the ability */
	UPROPERTY(BlueprintReadOnly)
	FGameplayTag InputTag = FGameplayTag();

	/** The GameplayTag which identifies the status the ability is currently at */
	UPROPERTY(BlueprintReadOnly)
	FGameplayTag StatusTag = FGameplayTag();

	/** The GameplayTag related to the ability's cooldown. This is the tag granted to the player's AbilitySystemComponent after
	 * the ability has been activated to prevent them from activating it again repetitively. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag CooldownTag = FGameplayTag();

	/** The GameplayTag which identifies the ability's type */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag AbilityType = FGameplayTag();

	/** The ability's icon image. Used when showing the ability (as a spell) on the overlay widget and on the SpellMenu */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const UTexture2D> Icon = nullptr;

	/** The ability's background material. Used when showing the ability (as a spell) on the overlay widget and on the SpellMenu */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const UMaterialInterface> BackgroundMaterial = nullptr;

	/** The minimum level the player must be at for the ability to become available to them */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 LevelRequirement = 1;

	/** The GameplayAbility class. Describes everything the ability does when activated */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> AbilityClass;

	/** Whether this ability is active */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool IsActive = false;
};

/**
 * DataAsset containing information about all abilities created for the player in the game. It's what stores any data needed
 * by gameplay mechanics to give new abilities to the player, activating abilities, manage cooldowns, showing abilities
 * on the HUD (also called spells in that specific context)
 */
UCLASS()
class AURA_API UAbilityInfo : public UDataAsset
{
	GENERATED_BODY()

public:
	/**
	 * Function that performs the lookup on the abilities array by a GameplayTag passed as parameter
	 * @param AbilityTag The GameplayTag which identifies the ability to be found
	 * @param bLogNotFound If true, logs an error message in case an ability with the passed in tag is not found 
	 * @return The info struct with data about the ability
	 */
	FAuraAbilityInfo FindAbilityInfoForTag(const FGameplayTag& AbilityTag, bool bLogNotFound = false) const;

	/** Contains information about all abilities the player can potentially use throughout the game*/
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AbilityInformation")	
	TArray<FAuraAbilityInfo> AbilityInformation;	
};
