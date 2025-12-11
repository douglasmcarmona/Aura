// Gameplay Ability System Course - Aura


#include "UI/WidgetController/SpellMenuWidgetController.h"

#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Player/AuraPlayerState.h"

void USpellMenuWidgetController::BroadcastInitialValues()
{
	CurrentSpellPoints = GetAuraPS()->GetSpellPoints();
	OnSpellPointsChangedDelegate.Broadcast(CurrentSpellPoints);	
	BroadcastAbilityInfo();
}

void USpellMenuWidgetController::BindCallbacksToDependencies()
{
	GetAuraASC()->OnAbilityStatusChanged.AddLambda([this](const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel, bool bSpellUnlocked)
	{
		if (CurrentSpellTag.MatchesTagExact(AbilityTag))
		{
			FString Description = FString();
			FString NextLevelDescription = FString();
			bool bEnableEquip = false;
			bool bEnableSpend = false;
			GetAuraASC()->GetDescriptionsByAbilityTag(AbilityTag, Description, NextLevelDescription, AbilityInfo);
			if (CurrentSpellTag.IsValid())
			{
				CurrentSpellStatusTag = StatusTag;
				ToggleWideButtonsEnabling(CurrentSpellStatusTag, bEnableEquip, bEnableSpend);				
			}
			else
			{
				ToggleWideButtonsEnabling(StatusTag, bEnableEquip, bEnableSpend);				
			}
			OnSpellSelected.Broadcast(FText::FromString(Description), FText::FromString(NextLevelDescription), bEnableEquip, bEnableSpend);
			if (bSpellUnlocked)
			{
				OnSpellUnlockedDelegate.Broadcast();
			}
		}
		if (AbilityInfo)
		{
			FAuraAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
			Info.StatusTag = StatusTag;
			AbilityInfoDelegate.Broadcast(Info);
		}
	});

	GetAuraASC()->OnAbilityEquipped.AddUObject(this, &USpellMenuWidgetController::OnAbilityEquipped);
	
	GetAuraPS()->OnSpellPointsChanged.AddLambda([this](int32 NewSpellPoints)
	{
		CurrentSpellPoints = NewSpellPoints;
		OnSpellPointsChangedDelegate.Broadcast(CurrentSpellPoints);
		FString Description = FString();
		FString NextLevelDescription = FString();
		bool bEnableEquip = false;
		bool bEnableSpend = false;
		GetAuraASC()->GetDescriptionsByAbilityTag(CurrentSpellTag, Description, NextLevelDescription,AbilityInfo);
		ToggleWideButtonsEnabling(CurrentSpellStatusTag, bEnableEquip, bEnableSpend);
		OnSpellSelected.Broadcast(FText::FromString(Description), FText::FromString(NextLevelDescription), bEnableEquip, bEnableSpend);
	});
}

void USpellMenuWidgetController::SpendSpellPointClicked()
{
	GetAuraASC()->ServerSpendSpellPoint(CurrentSpellTag);	
}

void USpellMenuWidgetController::ToggleWideButtonsEnabling(const FGameplayTag& StatusTag, bool& bEquipButtonEnabled,
	bool& bSpendSpellPointButtonEnabled) const
{
	bEquipButtonEnabled = false;
	bSpendSpellPointButtonEnabled = false;
	int32 StatusCase = 0;
	const FAuraGameplayTags& AuraTags = FAuraGameplayTags::Get();

	if (StatusTag.MatchesTagExact(AuraTags.Abilities_Status_Locked)) StatusCase = 1;
	else if (StatusTag.MatchesTagExact(AuraTags.Abilities_Status_Eligible)) StatusCase = 2;
	else if (StatusTag.MatchesTagExact(AuraTags.Abilities_Status_Unlocked)) StatusCase = 3;
	else if (StatusTag.MatchesTagExact(AuraTags.Abilities_Status_Equipped)) StatusCase = 4;

	bEquipButtonEnabled = StatusCase >= 3;
	bSpendSpellPointButtonEnabled = StatusCase >= 2 && CurrentSpellPoints > 0;	
}

void USpellMenuWidgetController::ProcessCurrentSpellSelected(const FGameplayTag& InCurrentSpellTag, const FGameplayTag& InCurrentSpellStatusTag)
{
	CurrentSpellTag = InCurrentSpellTag;
	CurrentSpellStatusTag = InCurrentSpellStatusTag;
	
	if (bWaitingForEquipSelection)
	{
		bWaitingForEquipSelection = false;
		WaitForEquipSelectionDelegate.Broadcast(CurrentSpellAbilityType, bWaitingForEquipSelection);		
	}

	if (CurrentSpellTag.IsValid())
	{
		FAuraAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(CurrentSpellTag);
		CurrentSpellAbilityType = Info.AbilityType;		
	}	
	
	FString Description = FString();
	FString NextLevelDescription = FString();
	bool bEnableEquip = false;
	bool bEnableSpend = false;
	GetAuraASC()->GetDescriptionsByAbilityTag(CurrentSpellTag, Description, NextLevelDescription, AbilityInfo);
	ToggleWideButtonsEnabling(CurrentSpellStatusTag, bEnableEquip, bEnableSpend);
	OnSpellSelected.Broadcast(FText::FromString(Description), FText::FromString(NextLevelDescription), bEnableEquip, bEnableSpend);	
}

void USpellMenuWidgetController::EquipButtonPressed()
{	
	const FGameplayTag SelectedStatus = GetAuraASC()->GetAbilityStatusTagFromAbilityTag(CurrentSpellTag);
	bWaitingForEquipSelection = true;
	WaitForEquipSelectionDelegate.Broadcast(CurrentSpellAbilityType, bWaitingForEquipSelection);

	if (SelectedStatus.MatchesTagExact(FAuraGameplayTags::Get().Abilities_Status_Equipped))
	{
		CurrentSelectedSlot = GetAuraASC()->GetAbilityInputTagFromAbilityTag(CurrentSpellTag);
	}
}

void USpellMenuWidgetController::SpellRowGlobePressed(const FGameplayTag& SlotTag, const FGameplayTag& SpellType)
{
	const FGameplayTag SelectedSpellType = AbilityInfo->FindAbilityInfoForTag(CurrentSpellTag).AbilityType;
	if (!bWaitingForEquipSelection || !SelectedSpellType.MatchesTagExact(SpellType)) return;

	GetAuraASC()->ServerEquipAbility(CurrentSpellTag, SlotTag);
}

void USpellMenuWidgetController::OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot)
{
	bWaitingForEquipSelection = false;
	const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();

	FAuraAbilityInfo LastSlotInfo;
	LastSlotInfo.InputTag = PreviousSlot;
	LastSlotInfo.StatusTag = GameplayTags.Abilities_Status_Unlocked;
	LastSlotInfo.AbilityTag = FGameplayTag::EmptyTag;
	AbilityInfoDelegate.Broadcast(LastSlotInfo);	

	FAuraAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
	Info.StatusTag = StatusTag;
	Info.InputTag = Slot;
	AbilityInfoDelegate.Broadcast(Info);

	WaitForEquipSelectionDelegate.Broadcast(Info.AbilityType, bWaitingForEquipSelection);
	OnSpellEquippedDelegate.Broadcast(AbilityTag);
}

void USpellMenuWidgetController::SpellMenuClosed()
{
	bWaitingForEquipSelection = false;
}