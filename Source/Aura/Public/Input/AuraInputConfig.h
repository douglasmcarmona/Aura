// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "AuraInputConfig.generated.h"

/**
 * Struct that creates InputAction-GameplayTag association, which is used when handling abilities (be that showing them on the HUD or
 * activating their gameplay mechanic effect
 */
USTRUCT(BlueprintType)
struct FAuraInputAction
{
	GENERATED_BODY()

	/** Actual input action - put in InputMappingContext */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class UInputAction> InputAction = nullptr;

	/** GameplayTag which identifies the input. Used when activating abilities */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag InputTag = FGameplayTag();
};

/**
 * Data asset used to drive input configuration  
 */
UCLASS()
class AURA_API UAuraInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	/**
	 * Handy function to get an InputAction on the DataAsset for a given GameplayTag
	 * @param InputTag the GameplayTag to be used as index
	 * @param bLogNotFound whether we should log an error if no InputAction is found
	 * @return the InputAction associated with the tag
	 */
	const UInputAction* FindAbilityInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound = false) const;

	/** Array of InputActions that have GameplayTags associated with them */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FAuraInputAction> AbilityInputActions;	
};
