// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UI/WidgetController/AuraWidgetController.h"
#include "SpellMenuWidgetController.generated.h"

/**
 * Triggers updates on the SpellMenu widget when a spell is selected
 * @param Description(FText) The description of the selected spell at its current level
 * @param NextLevelDescription(FText) The description of the selected spell at its next level
 * @param bEnableEquipButton(bool) True if the SpellMenu 'Equip' button should be enabled to equip the selected spell. False otherwise
 * @param bEnableSpendSpellPointButton(bool) True if the SpellMenu 'Spend Point' button should be enabled to unlock/upgrade the selected spell. False otherwise
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnSpellSelectedDelegate, FText, Description, FText, NextLevelDescription, bool, bEnableEquipButton, bool, bEnableSpendSpellPointButton);

/**
 * Triggers visual feedback effects on the SpellMenu when the 'Equip' button is clicked
 * @param AbilityTypeTag(FGameplayTag) The type of the selected spell
 * @param StartOrStop(bool) True to start playing the effects. False to stop them
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FWaitForEquipSelectionSignature, const FGameplayTag&, AbilityTypeTag, const bool, StartOrStop);

/**
 * Informs widgets that a spell has been equipped
 * @param AbilityTag(FGameplayTag) The GameplayTag which identifies the equipped spell
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpellEquippedSignature, const FGameplayTag&, AbilityTag);

/**
 * Informs widgets that a spell has been unlocked
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSpellUnlockedSignature);

/**
 * WidgetController specialization responsible for handling data regarding spells (abilities). It's main dependant is the SpellMenu widget.
 * Allows the player to manage their spells, that being unlocking, upgrading, equipping and reading their descriptions.
 */
UCLASS(BlueprintType, Blueprintable)
class AURA_API USpellMenuWidgetController : public UAuraWidgetController
{
	GENERATED_BODY()

public:
	/* AuraWidgetController override */
	virtual void BroadcastInitialValues() override;
	/* AuraWidgetController override */
	virtual void BindCallbacksToDependencies() override;

	/**
	 * Starts the Spell Point spending pipeline. Responds to a button click on the SpellMenu widget
	 */
	UFUNCTION(BlueprintCallable)
	void SpendSpellPointClicked();

	/**
	 * Handles visual feedback when the player selects a spell (ability) in the tree
	 * @param InCurrentSpellTag The GameplayTag which identifies the selected spell
	 * @param InCurrentSpellStatusTag The GameplayTag which identifies the status of the selected spell
	 */
	UFUNCTION(BlueprintCallable)
	void ProcessCurrentSpellSelected(const FGameplayTag& InCurrentSpellTag, const FGameplayTag& InCurrentSpellStatusTag);

	/**
	 * Handles visual feedback when the 'Equip' button on the SpellMenu widget is clicked
	 */
	UFUNCTION(BlueprintCallable)
	void EquipButtonPressed();

	/**
	 * Handles the event of clicking on a spell globe on the equipped spell row subwidget. This is what effectively starts
	 * the spell equipping pipeline
	 * @param SlotTag The GameplayTag which identifies the input the spell has been assigned to
	 * @param SpellType The GameplayTag which identifies the type of the equipped spell
	 */
	UFUNCTION(BlueprintCallable)
	void SpellRowGlobePressed(const FGameplayTag& SlotTag, const FGameplayTag& SpellType);

	/**
	 * Handles any relevant internal setting when the spell menu widget is destroyed at runtime
	 */
	UFUNCTION(BlueprintCallable)
	void SpellMenuClosed();

	/**
	 * (UAuraAbilitySystemComponent::OnSpellEquipped callback) Updates data on the SpellMenu when the equipping spell execution pipeline ends 
	 * @param AbilityTag The GameplayTag which identifies the equipped ability
	 * @param StatusTag The GameplayTag which identifies the updated status of the equipped ability
	 * @param Slot The GameplayTag which identifies the input the ability has been assigned to
	 * @param PreviousSlot The GameplayTag which identifies the input the ability was previously assigned to
	 */
	void OnAbilityEquipped(const FGameplayTag& AbilityTag,	const FGameplayTag& StatusTag, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot);
	
	
	UPROPERTY(BlueprintAssignable, Category = "PlayerStats")
	FOnPlayerStatChangedSignature OnSpellPointsChangedDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnSpellSelectedDelegate OnSpellSelected;
	
	UPROPERTY(BlueprintAssignable)
	FWaitForEquipSelectionSignature WaitForEquipSelectionDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnSpellEquippedSignature OnSpellEquippedDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnSpellUnlockedSignature OnSpellUnlockedDelegate;

protected:
	/**
	 * Handle the variables responsible for enabling the 'Equip' and 'Spend Point' buttons on the SpellMenu
	 * @param StatusTag The GameplayTag which identifies the status of the currently selected ability on the menu
	 * @param bEquipButtonEnabled 
	 * @param bSpendSpellPointButtonEnabled 
	 */
	void ToggleWideButtonsEnabling(const FGameplayTag& StatusTag, bool& bEquipButtonEnabled, bool& bSpendSpellPointButtonEnabled) const;

	/** The GameplayTag which identifies the spell that is currently selected on the SpellMenu widget */
	FGameplayTag CurrentSpellTag;

	/** The GameplayTag which identifies the status of the spell that is currently selected on the SpellMenu widget */
	FGameplayTag CurrentSpellStatusTag;

	/** The GameplayTag which identifies the type of the spell that is currently selected on the SpellMenu widget */
	FGameplayTag CurrentSpellAbilityType;

	/** The GameplayTag which identifies the input the current selected spell on the SpellMenu widget is assigned to */
	FGameplayTag CurrentSelectedSlot;

private:
	/**
	 * True if the SpellMenu widget should keep playing the visual feedback effects while waiting for the player to equip a spell.
	 * False if the effects should be stopped
	 */
	bool bWaitingForEquipSelection = false;

	/** Auxiliary variable which keeps track of the player's spell points count. Used to control enabling of the 'Equip' and 'Spend Point' buttons */
	int32 CurrentSpellPoints = 0;
};
