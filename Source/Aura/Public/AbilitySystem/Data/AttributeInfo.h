// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "AttributeSet.h"
#include "AttributeInfo.generated.h"

/**
 * Represents information about an attribute in the game
 */
USTRUCT(BlueprintType)
struct FAuraAttributeInfo
{
	GENERATED_BODY()

	/** The GameplayTag which identifies the Attribute */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag AttributeTag = FGameplayTag();

	/** The name given to the attribute */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FText AttributeName = FText();

	/** Brief description about the meaning of the attribute */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FText AttributeDescription = FText();

	/** The current value of the attribute */
	UPROPERTY(BlueprintReadOnly)
	float AttributeValue = 0.f;

	/** The structure responsible for managing all manipulations on the attribute in the Gameplay Ability System context */
	UPROPERTY(EditDefaultsOnly)
	FGameplayAttribute AttributeStruct;
};

/**
 * DataAsset containing information about all attributes the characters have in the game. Consulted mainly during combat
 * mechanics
 */

UCLASS()
class AURA_API UAttributeInfo : public UDataAsset
{
	GENERATED_BODY()

public:
	/**
	 * Function that performs the lookup on the attributes array by a GameplayTag passed as parameter
	 * @param AttributeTag The GameplayTag which identifies the attribute to be found
	 * @param bLogNotFound If true, logs an error message in case an ability with the passed in tag is not found
	 * @return The info struct with data about the attribute
	 */
	FAuraAttributeInfo FindAttributeInfoForTag(const FGameplayTag& AttributeTag, bool bLogNotFound = false) const;

	/** The array with the actual data about the attributes */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FAuraAttributeInfo> AttributeInformation;
	
};
