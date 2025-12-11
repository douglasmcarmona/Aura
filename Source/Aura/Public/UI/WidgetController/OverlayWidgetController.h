// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/AuraWidgetController.h"
#include "GameplayTagContainer.h"
#include "OverlayWidgetController.generated.h"

struct FAuraLevelUpInfo;
class ULevelUpInfo;
struct FAuraAbilityInfo;
class UAuraAbilitySystemComponent;
class UAuraUserWidget;
class UAbilityInfo;

/**
 * Represents the structure of a TableRow of the DataTable that holds data needed to send messages to the player through
 * the OverlayWidgetController. After the row is parsed, the UserWidget shows this as a pop-up message
 */
USTRUCT(BlueprintType)
struct FUIWidgetRow : public FTableRowBase
{
	GENERATED_BODY()

	/** The GameplayTag which identifies the Message */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag MessageTag = FGameplayTag();

	/** The message text */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText Message = FText();

	/** The class used to instantiate the message widget */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UAuraUserWidget> WidgetClass;

	/** An image to be shown along the message */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UTexture2D> WidgetImage;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMessageReceivedSignature, FUIWidgetRow, Row);

/**
 * Sends the updated value of an attribute after it's been successfully changed
 * @param Value The attribute's updated value
 * @param InitialValue True, if the value sent is the default one. False otherwise 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAttributeChangedSignature, float, Value, bool, InitialValue);

/**
 * Sends the updated value of the player's level property after it's been successfullt changed
 * @param NewLevel The player's level up to date
 * @param bInGameLevelUp True, if the value was updated when the player actually leveled up in game. False otherwise (such as loading saved game data)
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerLevelChangedSignature, int32, NewLevel, bool, bInGameLevelUp);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityActivatedSignature, const FGameplayTag&, AbilityTag);

struct FOnAttributeChangeData;

/**
 * WidgetController specialization responsible for serving the Overlay widget. It's the always visible widget the player
 * sees that shows values with considerate changing frequency, such as health, mana, level, equipped spells, etc.
 */
UCLASS(BlueprintType, Blueprintable)
class AURA_API UOverlayWidgetController : public UAuraWidgetController
{
	GENERATED_BODY()

public:
	/* AuraWidgetController override */
	virtual void BroadcastInitialValues() override;
	/* AuraWidgetController override */
	virtual void BindCallbacksToDependencies() override;

	/**
	 * Gets a spell's original cooldown time
	 * @param SpellTag The GameplayTag which identifies the spell
	 * @return The spell's original cooldown
	 */
	UFUNCTION(BlueprintPure)
	float GetSpellOriginalCooldownBySpellTag(const FGameplayTag& SpellTag);

	/**
	 * Gets a DataTable row researched by a GameplayTag
	 * @tparam T The DataTable's element type
	 * @param DataTable The DataTable to be researched
	 * @param Tag The GameplayTag used as index
	 * @return The table row containing the data found
	 */
	template<typename T>
	T* GetDataTableRowByTag(UDataTable* DataTable, FGameplayTag Tag);
	
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnManaChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxManaChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Messages")
	FOnMessageReceivedSignature OnMessageReceived;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Abilities")
	FOnAbilityActivatedSignature OnAbilityActivated;

	UPROPERTY(BlueprintAssignable, Category = "PlayerStats")
	FOnAttributeChangedSignature OnXPChangedDelegate;

	UPROPERTY(BlueprintAssignable, Category = "PlayerStats")
	FOnPlayerLevelChangedSignature OnPlayerLevelChangedDelegate;
	
protected:
	/**
	 * (AAuraPlayerState::OnXPChanged callback) Sends the updated XP value to update the XP bar widget 
	 * @param NewXP XP updated value
	 */
	void OnXPChanged(int32 NewXP);

	/**
	 * (UAuraAbilitySystemComponent::OnAbilityEquipped callback) Updates the spell bar when an ability is equipped
	 * @param AbilityTag The ability being equipped
	 * @param StatusTag The GameplayTag which identifies the status of the ability
	 * @param Slot The GameplayTag which identifies the input the ability will be assigned to
	 * @param PreviousSlot The GameplayTag which identifies the input the ability was previously assigned to.
	 */
	void OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot) const;

	/**
	 * Checks if the player has enough mana to cast a spell. The Overlay updates the spell globe accordingly to this check
	 * @param CurrentMana The player's current mana amount
	 * @param AbilityTag The GameplayTag which identifies the spell 
	 * @return True, if the player can cast the spell. False otherwise
	 */
	UFUNCTION(BlueprintPure)
	bool CanSpendAbilityManaCost(const float CurrentMana, const FGameplayTag& AbilityTag);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Widget Data")
	TObjectPtr<UDataTable> MessageWidgetDataTable;

	/** Used by spell globes to properly handle cooldowns interrupted when a spell is unequipped that should be
	 * resumed when equipped again later on */
	UPROPERTY(BlueprintReadOnly)
	TMap<FGameplayTag, float> AbilityCooldownsTimeRemaining;
};



template<typename T>
inline T* UOverlayWidgetController::GetDataTableRowByTag(UDataTable* DataTable, FGameplayTag Tag)
{
	return DataTable->FindRow<T>(Tag.GetTagName(), TEXT(""));
}
