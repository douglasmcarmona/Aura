// Gameplay Ability System Course - Aura

#include "UI/WidgetController/OverlayWidgetController.h"

#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/Ability/AuraGameplayAbility.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Data/LevelUpInfo.h"
#include "Player/AuraPlayerState.h"

void UOverlayWidgetController::BroadcastInitialValues()
{	
	OnHealthChanged.Broadcast(GetAuraAS()->GetHealth(), true);
	OnMaxHealthChanged.Broadcast(GetAuraAS()->GetMaxHealth(), true);	
	OnManaChanged.Broadcast(GetAuraAS()->GetMana(), true);
	OnMaxManaChanged.Broadcast(GetAuraAS()->GetMaxMana(), true);
	
	OnXPChangedDelegate.Broadcast(0.f, true);
	OnPlayerLevelChangedDelegate.Broadcast(GetAuraPS()->LevelUpInfo->FindLevelForXP(0.f), false);	

	if (GetAuraASC()->bStartupAbilitiesGiven)
	{
		UE_LOG(LogTemp, Warning, TEXT("Abilities Given. Broadcasting..."));
		BroadcastAbilityInfo();
	}
}

void UOverlayWidgetController::BindCallbacksToDependencies()
{
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetAuraAS()->GetHealthAttribute())
		.AddLambda(
			[this](const FOnAttributeChangeData& Data) {
				OnHealthChanged.Broadcast(Data.NewValue, false);
			}
		);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetAuraAS()->GetMaxHealthAttribute())
		.AddLambda(
			[this](const FOnAttributeChangeData& Data) {
				OnMaxHealthChanged.Broadcast(Data.NewValue, false);
			}
		);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetAuraAS()->GetManaAttribute())
		.AddLambda(
			[this](const FOnAttributeChangeData& Data) {
				OnManaChanged.Broadcast(Data.NewValue, false);
			}
		);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetAuraAS()->GetMaxManaAttribute())
		.AddLambda(
			[this](const FOnAttributeChangeData& Data) {
				OnMaxManaChanged.Broadcast(Data.NewValue, false);
			}
		);

	if (GetAuraASC())
	{
		GetAuraASC()->OnAbilityEquipped.AddUObject(this, &UOverlayWidgetController::OnAbilityEquipped);
		if (GetAuraASC()->bStartupAbilitiesGiven)
		{
			BroadcastAbilityInfo();
		}
		else
		{
			GetAuraASC()->OnAbilitiesGiven.AddUObject(this, &UOverlayWidgetController::BroadcastAbilityInfo);
		}
		
		GetAuraASC()->OnEffectAssetTagsReceived.AddLambda(
		[this](const FGameplayTagContainer& AssetTags) {
			const FGameplayTag MessageTag = FGameplayTag::RequestGameplayTag(FName("Message"));
			for (auto Tag : AssetTags)
			{
				if (Tag.MatchesTag(MessageTag))
				{
					const FUIWidgetRow* Row = GetDataTableRowByTag<FUIWidgetRow>(MessageWidgetDataTable, Tag);
					OnMessageReceived.Broadcast(*Row);
				}
			}
		});
		
		GetAuraASC()->OnAbilityActivated.AddLambda([this](const FGameplayTag& AbilityTag)
		{
			OnAbilityActivated.Broadcast(AbilityTag);
		});
		
		GetAuraPS()->OnXPChanged.AddUObject(this, &UOverlayWidgetController::OnXPChanged);
		GetAuraPS()->OnLevelChanged.AddLambda([this](int32 NewLevel, bool bInGameLevelUp)
		{
			OnPlayerLevelChangedDelegate.Broadcast(NewLevel, bInGameLevelUp);
		});		
	}
}

float UOverlayWidgetController::GetSpellOriginalCooldownBySpellTag(const FGameplayTag& SpellTag)
{
	const FGameplayAbilitySpec* SpellSpec = GetAuraASC()->GetSpecFromAbilityTag(SpellTag);
	if (!SpellSpec) return 0.f;

	const UAuraGameplayAbility* AuraSpell = Cast<UAuraGameplayAbility>(SpellSpec->Ability);
	if (!AuraSpell) return 0.f;

	return AuraSpell->GetCooldown();
}

void UOverlayWidgetController::OnXPChanged(int32 NewXP)
{	
	ULevelUpInfo* LevelUpInfo = GetAuraPS()->LevelUpInfo;
	
	int32 CurrentLevel = LevelUpInfo->FindLevelForXP(NewXP);

	if (CurrentLevel <= LevelUpInfo->LevelInformation.Num() && CurrentLevel > 0)
	{
		const int32 PreviousLevelUpRequirement = LevelUpInfo->LevelInformation[CurrentLevel-1].LevelUpRequirement;
		const int32 CurrentLevelUpRequirement = LevelUpInfo->LevelInformation[CurrentLevel].LevelUpRequirement;
		const float XPPercent = static_cast<float>(NewXP) / static_cast<float>(PreviousLevelUpRequirement + CurrentLevelUpRequirement);
		OnXPChangedDelegate.Broadcast(XPPercent, false);
	}
}

void UOverlayWidgetController::OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag,
	const FGameplayTag& Slot, const FGameplayTag& PreviousSlot) const
{	
	const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();

	FAuraAbilityInfo LastSlotInfo;
	LastSlotInfo.InputTag = PreviousSlot;
	LastSlotInfo.StatusTag = GameplayTags.Abilities_Status_Unlocked;
	LastSlotInfo.AbilityTag = FGameplayTag::EmptyTag;	
	AbilityInfoDelegate.Broadcast(LastSlotInfo);

	FAuraAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
	Info.StatusTag = StatusTag;
	Info.InputTag = Slot;
	Info.IsActive = AuraAbilitySystemComponent->GetSpecFromAbilityTag(Info.AbilityTag)->IsActive();
	AbilityInfoDelegate.Broadcast(Info);
}

bool UOverlayWidgetController::CanSpendAbilityManaCost(const float CurrentMana, const FGameplayTag& AbilityTag)
{
	const FGameplayAbilitySpec* Spec = GetAuraASC()->GetSpecFromAbilityTag(AbilityTag);
	const UAuraGameplayAbility* AuraAbility = nullptr;
	
	if (Spec)
	{
		AuraAbility = Cast<UAuraGameplayAbility>(Spec->Ability);
	}
	if (AuraAbility)
	{	 
		return AuraAbility->GetManaCost(Spec->Level, GetAuraASC()) <= CurrentMana;
	}
	
	return true;
}
