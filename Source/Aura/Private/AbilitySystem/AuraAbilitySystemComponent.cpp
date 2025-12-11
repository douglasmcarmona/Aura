// Gameplay Ability System Course - Aura

#include "AbilitySystem/AuraAbilitySystemComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "AbilitySystem/Ability/AuraGameplayAbility.h"
#include "AbilitySystem/Ability/AuraDamageGameplayAbility.h"
#include "Aura/AuraLogChannels.h"
#include "Interaction/PlayerInterface.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Game/LoadScreenSaveGame.h"

void UAuraAbilitySystemComponent::AbilityActorInfoSet()
{
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UAuraAbilitySystemComponent::ClientEffectApplied);
}

void UAuraAbilitySystemComponent::ClientEffectApplied_Implementation(UAbilitySystemComponent* AbilitySystemComponent,
                                                                     const FGameplayEffectSpec& EffectSpec,
                                                                     FActiveGameplayEffectHandle ActiveEffectHandle)
{
	FGameplayTagContainer TagContainer;
	EffectSpec.GetAllAssetTags(TagContainer);
	OnEffectAssetTagsReceived.Broadcast(TagContainer);
}

void UAuraAbilitySystemComponent::AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& AbilityClasses)
{
	for (TSubclassOf<UGameplayAbility> AbilityClass : AbilityClasses)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		if (const UAuraGameplayAbility* AuraAbility = Cast<UAuraGameplayAbility>(AbilitySpec.Ability))
		{
			AbilitySpec.DynamicAbilityTags.AddTag(AuraAbility->StartupInputTag);
			AbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Abilities_Status_Equipped);
			AbilitySpec.SourceObject = this;
			GiveAbility(AbilitySpec);
		}
	}
	bStartupAbilitiesGiven = true;
	OnAbilitiesGiven.Broadcast();
}

void UAuraAbilitySystemComponent::AddCharacterPassiveAbilities(
	const TArray<TSubclassOf<UGameplayAbility>>& PassiveAbilityClasses)
{
	for (const TSubclassOf<UGameplayAbility> AbilityClass : PassiveAbilityClasses)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		AbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Abilities_Status_Equipped);
		AbilitySpec.SourceObject = this;
		GiveAbilityAndActivateOnce(AbilitySpec);
	}
}

void UAuraAbilitySystemComponent::AddCharacterAbilitiesFromSaveData(const ULoadScreenSaveGame* SaveData)
{
	for (const FSavedAbility& LoadedAbility : SaveData->SavedAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(LoadedAbility.GameplayAbility, LoadedAbility.AbilityLevel);		
		AbilitySpec.DynamicAbilityTags.AddTag(LoadedAbility.AbilityStatus);
		AbilitySpec.DynamicAbilityTags.AddTag(LoadedAbility.AbilitySlot);
		AbilitySpec.SourceObject = this;
		GiveAbility(AbilitySpec);

		if (LoadedAbility.AbilityType.MatchesTagExact(FAuraGameplayTags::Get().Abilities_Type_Passive)
			&& LoadedAbility.AbilityStatus.MatchesTagExact(FAuraGameplayTags::Get().Abilities_Status_Equipped))
		{
			TryActivateAbility(AbilitySpec.Handle);
		}
	}
	bStartupAbilitiesGiven = true;
	OnAbilitiesGiven.Broadcast();
}

void UAuraAbilitySystemComponent::AbilityInputPressed(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		UGameplayAbility* PrimaryInstance = AbilitySpec.GetPrimaryInstance();
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputPressed(AbilitySpec);
			if (AbilitySpec.IsActive() && PrimaryInstance)
			{
				InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, AbilitySpec.Handle, PrimaryInstance->GetCurrentActivationInfo().GetActivationPredictionKey());
			}
			break;
		}
	}	
}

void UAuraAbilitySystemComponent::AbilityInputHeld(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputPressed(AbilitySpec);
			if (!AbilitySpec.IsActive())
			{
				TryActivateAbility(AbilitySpec.Handle);
				OnAbilityActivated.Broadcast(GetAbilityTagFromSpec(AbilitySpec));
			}
			break;
		}
	}
}

void UAuraAbilitySystemComponent::AbilityInputReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		UGameplayAbility* PrimaryInstance = AbilitySpec.GetPrimaryInstance();
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag) && AbilitySpec.IsActive() && PrimaryInstance)
		{
			AbilitySpecInputReleased(AbilitySpec);
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, AbilitySpec.Handle, PrimaryInstance->GetCurrentActivationInfo().GetActivationPredictionKey());
			break;
		}
	}
}

int32 UAuraAbilitySystemComponent::GetSpellCountByDamageTypeTag(const FGameplayTag& DamageTypeTag) const
{
	int32 SpellCounter = 0;
	TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;
	GetAllAbilities(AbilitySpecHandles);

	for (const FGameplayAbilitySpecHandle& SpecHandle : AbilitySpecHandles)
	{
		UAuraDamageGameplayAbility* AuraDamageAbility = Cast<UAuraDamageGameplayAbility>(
			FindAbilitySpecFromHandle(SpecHandle)->Ability);
		if (AuraDamageAbility && AuraDamageAbility->MainDamageType.MatchesTagExact(DamageTypeTag))
		{
			SpellCounter += 1;
		}
	}
	return SpellCounter;
}

void UAuraAbilitySystemComponent::ForEachAbility(const FForEachAbility& Delegate)
{
	FScopedAbilityListLock ActiveScopeLock(*this);	
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!Delegate.ExecuteIfBound(AbilitySpec))
		{
			UE_LOG(LogAura, Error, TEXT("Failed to execute delegate in %hs"), __FUNCTION__);
		}
	}
}

FGameplayTag UAuraAbilitySystemComponent::GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	if (AbilitySpec.Ability)
	{
		for (FGameplayTag Tag : AbilitySpec.Ability->AbilityTags)
		{
			if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Abilities"))))
			{
				return Tag;
			}
		}
	}
	return FGameplayTag();
}

FGameplayTag UAuraAbilitySystemComponent::GetAbilityInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	if (AbilitySpec.Ability)
	{
		for (FGameplayTag Tag : AbilitySpec.DynamicAbilityTags)
		{
 			if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Input"))))
			{
				return Tag;
			}
		}
	}
	return FGameplayTag();
}

FGameplayTag UAuraAbilitySystemComponent::GetAbilityStatusTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	if (AbilitySpec.Ability)
	{
		for (FGameplayTag Tag : AbilitySpec.DynamicAbilityTags)
		{
			if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Abilities.Status"))))
			{
				return Tag;
			}
		}
	}
	return FGameplayTag();
}

FGameplayTag UAuraAbilitySystemComponent::GetAbilityStatusTagFromAbilityTag(const FGameplayTag& AbilityTag)
{
	if (const FGameplayAbilitySpec* Spec = GetSpecFromAbilityTag(AbilityTag))
	{
		return GetAbilityStatusTagFromSpec(*Spec);
	}
	return FGameplayTag();
}

FGameplayTag UAuraAbilitySystemComponent::GetAbilityInputTagFromAbilityTag(const FGameplayTag& AbilityTag)
{
	if (const FGameplayAbilitySpec* Spec = GetSpecFromAbilityTag(AbilityTag))
	{
		return GetAbilityInputTagFromSpec(*Spec);
	}
	return FGameplayTag();
}

FGameplayAbilitySpec* UAuraAbilitySystemComponent::GetSpecFromAbilityTag(const FGameplayTag& AbilityTag)
{
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		for (const FGameplayTag& SpecTag : AbilitySpec.Ability.Get()->AbilityTags)
		{
			if (SpecTag.MatchesTag(AbilityTag))
			{				
				return &AbilitySpec;				
			}
		}
	}
	return nullptr;
}

FGameplayAbilitySpec* UAuraAbilitySystemComponent::GetSpecFromSlot(const FGameplayTag& Slot)
{
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(Slot))
		{
			return &AbilitySpec;
		}
	}
	return nullptr;
}

bool UAuraAbilitySystemComponent::IsPassiveAbility(const FGameplayAbilitySpec& AbilitySpec) const
{	
	if (const UAbilityInfo* AbilityInfo = UAuraAbilitySystemFunctionLibrary::GetAbilityInfo(GetAvatarActor()))
	{
		const FGameplayTag& AbilityTag = GetAbilityTagFromSpec(AbilitySpec);
		const FAuraAbilityInfo& Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
		return Info.AbilityType.MatchesTagExact(FAuraGameplayTags::Get().Abilities_Type_Passive);
	}
	
	return false;
}

bool UAuraAbilitySystemComponent::SlotIsEmpty(const FGameplayTag& Slot)
{
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(Slot)) return false;
	}
	return true;
}

bool UAuraAbilitySystemComponent::AbilityHasSlot(const FGameplayAbilitySpec* Spec, const FGameplayTag& Slot)
{
	if (Spec)
	{
		return Spec->DynamicAbilityTags.HasTagExact(Slot);
	}
	return false;
}

bool UAuraAbilitySystemComponent::AbilityHasAnySlot(const FGameplayAbilitySpec& Spec)
{
	return Spec.DynamicAbilityTags.HasTag(FGameplayTag::RequestGameplayTag(FName("Input")));
}

void UAuraAbilitySystemComponent::UpgradeAttribute(const FGameplayTag& AttributeTag)
{
	if (GetAvatarActor()->Implements<UPlayerInterface>() && IPlayerInterface::Execute_GetAttributePoints(GetAvatarActor()) > 0)
	{
		ServerUpgradeAttribute(AttributeTag);
	}
}

void UAuraAbilitySystemComponent::UpdateAbilityStatuses(int32 Level)
{
	UAbilityInfo* AbilityInfo = UAuraAbilitySystemFunctionLibrary::GetAbilityInfo(GetAvatarActor());
	if (!AbilityInfo) return;

	for (const FAuraAbilityInfo& Info : AbilityInfo->AbilityInformation)
	{
		if (Info.LevelRequirement > Level || !Info.AbilityTag.IsValid()) continue;

		if (GetSpecFromAbilityTag(Info.AbilityTag) == nullptr)
		{
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Info.AbilityClass, 1);
			AbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Abilities_Status_Eligible);
			AbilitySpec.SourceObject = this;
			GiveAbility(AbilitySpec);
			MarkAbilitySpecDirty(AbilitySpec); // force replication
			ClientUpdateAbilityStatus(Info.AbilityTag, FAuraGameplayTags::Get().Abilities_Status_Eligible, 1, false);
		}
	}
}

bool UAuraAbilitySystemComponent::GetDescriptionsByAbilityTag(const FGameplayTag& AbilityTag, FString& OutDescription, FString& OutNextLevelDescription, const UAbilityInfo* AbilityInfo)
{
	if (const FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag))
	{
		if (UAuraGameplayAbility* AuraAbility = Cast<UAuraGameplayAbility>(AbilitySpec->Ability))
		{
			OutDescription = AuraAbility->GetDescription(AbilitySpec->Level, this);
			OutNextLevelDescription = AuraAbility->GetNextLevelDescription(AbilitySpec->Level + 1, this);
			return true;
		}
	}

	if (!AbilityTag.IsValid())
	{
		OutDescription = FString();
	}
	else
	{		
		OutDescription = UAuraGameplayAbility::GetLockedDescription(AbilityInfo->FindAbilityInfoForTag(AbilityTag).LevelRequirement);		
	}
	
	OutNextLevelDescription = FString();
	return false;
}

void UAuraAbilitySystemComponent::ClearSlotFromAbilitySpec(FGameplayAbilitySpec* AbilitySpec)
{
	const FGameplayTag Slot = GetAbilityInputTagFromSpec(*AbilitySpec);
	AbilitySpec->DynamicAbilityTags.RemoveTag(Slot);	
}

void UAuraAbilitySystemComponent::ClearSlot(const FGameplayTag& Slot)
{
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilityHasSlot(&AbilitySpec, Slot))
		{
			ClearSlotFromAbilitySpec(&AbilitySpec);
		}
	}
}

void UAuraAbilitySystemComponent::MulticastChangePassiveSpellEffectActiveStatus_Implementation(const FGameplayTag& AbilityTag, const bool bActivateDeactivate)
{
	OnPassiveSpellActiveStatusChanged.Broadcast(AbilityTag, bActivateDeactivate);
}

void UAuraAbilitySystemComponent::ServerEquipAbility_Implementation(const FGameplayTag& AbilityTag,	const FGameplayTag& Slot)
{
	if (FGameplayAbilitySpec* Spec = GetSpecFromAbilityTag(AbilityTag))
	{
		const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();
		const FGameplayTag& PreviousSlot = GetAbilityInputTagFromSpec(*Spec);
		FGameplayTag Status = GetAbilityStatusTagFromSpec(*Spec);		

		if (!Status.MatchesTagExact(GameplayTags.Abilities_Status_Unlocked) && !Status.MatchesTagExact(GameplayTags.Abilities_Status_Equipped))
		{
			ClientEquipAbility(AbilityTag, Status, Slot, PreviousSlot);
			return;
		}
		
		if (!SlotIsEmpty(Slot))
		{
			FGameplayAbilitySpec* SpecWithSlot = GetSpecFromSlot(Slot);
			const FGameplayTag& SpecWithSlotAbilityTag = GetAbilityTagFromSpec(*SpecWithSlot); 
			if (AbilityTag.MatchesTagExact(SpecWithSlotAbilityTag))
			{
				ClientEquipAbility(AbilityTag, Status, Slot, PreviousSlot);
				return;
			}
			if (IsPassiveAbility(*SpecWithSlot))
			{
				MulticastChangePassiveSpellEffectActiveStatus(SpecWithSlotAbilityTag, false);
				OnPassiveAbilityDeactivated.Broadcast(SpecWithSlotAbilityTag);
			}
			SpecWithSlot->DynamicAbilityTags.RemoveTag(GameplayTags.Abilities_Status_Equipped);
			SpecWithSlot->DynamicAbilityTags.AddTag(GameplayTags.Abilities_Status_Unlocked);
			ClearSlotFromAbilitySpec(SpecWithSlot);
			MarkAbilitySpecDirty(*SpecWithSlot);
		}

		const bool SpecHasSlot = AbilityHasAnySlot(*Spec);
		if (!SpecHasSlot && IsPassiveAbility(*Spec))
		{
			MulticastChangePassiveSpellEffectActiveStatus(AbilityTag, true);
			TryActivateAbility(Spec->Handle);
		}

		if (SpecHasSlot)
		{
			ClearSlotFromAbilitySpec(Spec);			
		}
		
		Spec->DynamicAbilityTags.AddTag(Slot);

		if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Unlocked))
		{
			Spec->DynamicAbilityTags.RemoveTag(Status);
			Status = GameplayTags.Abilities_Status_Equipped;
			Spec->DynamicAbilityTags.AddTag(Status);			
		}
		
		MarkAbilitySpecDirty(*Spec);
		ClientEquipAbility(AbilityTag, Status, Slot, PreviousSlot);
	}
}

void UAuraAbilitySystemComponent::ClientEquipAbility_Implementation(const FGameplayTag& AbilityTag,	const FGameplayTag& StatusTag, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot)
{
	OnAbilityEquipped.Broadcast(AbilityTag, StatusTag, Slot, PreviousSlot);
}

void UAuraAbilitySystemComponent::ServerSpendSpellPoint_Implementation(const FGameplayTag& AbilityTag)
{
	if (FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag))
	{
		if (GetAvatarActor()->Implements<UPlayerInterface>())
		{
			IPlayerInterface::Execute_AddToSpellPoints(GetAvatarActor(), -1);
		}

		const FAuraGameplayTags GameplayTags = FAuraGameplayTags::Get();
		FGameplayTag Status = GetAbilityStatusTagFromSpec(*AbilitySpec);
		bool bSpellUnlocked = false;

		if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Eligible))
		{
			AbilitySpec->DynamicAbilityTags.RemoveTag(Status);
			Status = GameplayTags.Abilities_Status_Unlocked;
			AbilitySpec->DynamicAbilityTags.AddTag(Status);
			bSpellUnlocked = true;
		}
		else if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Unlocked) || Status.MatchesTagExact(GameplayTags.Abilities_Status_Equipped))
		{
			AbilitySpec->Level += 1;
		}

		ClientUpdateAbilityStatus(AbilityTag, Status, AbilitySpec->Level, bSpellUnlocked);
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}

void UAuraAbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();
	if (!bStartupAbilitiesGiven)
	{
		bStartupAbilitiesGiven = true;
		OnAbilitiesGiven.Broadcast();
	}
}

void UAuraAbilitySystemComponent::ClientUpdateAbilityStatus_Implementation(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel, bool bSpellUnlocked)
{
	OnAbilityStatusChanged.Broadcast(AbilityTag, StatusTag, AbilityLevel, bSpellUnlocked);
}

void UAuraAbilitySystemComponent::ServerUpgradeAttribute_Implementation(const FGameplayTag& AttributeTag)
{
	FGameplayEventData Payload;
	Payload.EventTag = AttributeTag;
	Payload.EventMagnitude = 1.f;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetAvatarActor(), AttributeTag, Payload);

	if (GetAvatarActor()->Implements<UPlayerInterface>())
	{
		IPlayerInterface::Execute_AddToAttributePoints(GetAvatarActor(), -1);
	}
}
