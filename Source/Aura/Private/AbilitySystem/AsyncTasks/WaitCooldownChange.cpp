// Gameplay Ability System Course - Aura


#include "AbilitySystem/AsyncTasks/WaitCooldownChange.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"

UWaitCooldownChange* UWaitCooldownChange::WaitForCooldownChange(UAbilitySystemComponent* AbilitySystemComponent,
                                                                const FGameplayTag& InCooldownTag)
{
	UWaitCooldownChange* WaitCooldownChange = NewObject<UWaitCooldownChange>();

	if (!IsValid(AbilitySystemComponent) || !InCooldownTag.IsValid())
	{
		WaitCooldownChange->EndTask();
		return nullptr;
	}
	
	WaitCooldownChange->AbilitySystemComponent = AbilitySystemComponent;
	WaitCooldownChange->CooldownTag = InCooldownTag;

	WaitCooldownChange->AbilitySystemComponent->RegisterGameplayTagEvent(InCooldownTag, EGameplayTagEventType::NewOrRemoved).AddUObject(WaitCooldownChange, &UWaitCooldownChange::CooldownChanged);
	WaitCooldownChange->AbilitySystemComponent->OnActiveGameplayEffectAddedDelegateToSelf.AddUObject(WaitCooldownChange, &UWaitCooldownChange::OnActiveEffectAdded);
	return WaitCooldownChange;	
}

void UWaitCooldownChange::EndTask()
{
	if (IsValid(AbilitySystemComponent))
	{
		AbilitySystemComponent->RegisterGameplayTagEvent(CooldownTag, EGameplayTagEventType::NewOrRemoved).RemoveAll(this);
	}
	
	SetReadyToDestroy();
	MarkAsGarbage();
}

void UWaitCooldownChange::PauseCooldown(const FGameplayTag& InCooldownTag) const
{
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->RemoveActiveEffectsWithGrantedTags(InCooldownTag.GetSingleTagContainer());		
		CooldownEnded.Broadcast(0.f);
	}
}

void UWaitCooldownChange::ResumeCooldown(const FGameplayTag& AbilityTag, const float InCooldown) const
{
	UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(AbilitySystemComponent);
	if (!AuraASC) return;
	
	const FGameplayAbilitySpec* AbilitySpec = AuraASC->GetSpecFromAbilityTag(AbilityTag);
	if (!AbilitySpec) return;

	const UGameplayEffect* CooldownEffect = AbilitySpec->Ability->GetCooldownGameplayEffect();
	if (!CooldownEffect) return;

	const FGameplayEffectSpecHandle CooldownSpecHandle = AuraASC->MakeOutgoingSpec(CooldownEffect->GetClass(), 1.f, AuraASC->MakeEffectContext());
	
	if (!CooldownSpecHandle.IsValid()) return;
	
	CooldownSpecHandle.Data.Get()->SetDuration(InCooldown, true);
	AuraASC->ApplyGameplayEffectSpecToSelf(*CooldownSpecHandle.Data);
	CooldownStarted.Broadcast(InCooldown);
}

void UWaitCooldownChange::CooldownChanged(const FGameplayTag InCooldownTag, int32 NewCount) const
{	
	if (NewCount == 0)
	{
		CooldownEnded.Broadcast(0.f);
	}
}

void UWaitCooldownChange::OnActiveEffectAdded(UAbilitySystemComponent* TargetASC,
	const FGameplayEffectSpec& SpecApplied, FActiveGameplayEffectHandle ActiveEffectHandle) const
{
	FGameplayTagContainer AssetTags;
	FGameplayTagContainer GrantedTags;

	SpecApplied.GetAllAssetTags(AssetTags);
	SpecApplied.GetAllGrantedTags(GrantedTags);

	if (AssetTags.HasTagExact(CooldownTag) || GrantedTags.HasTagExact(CooldownTag))
	{
		CooldownStarted.Broadcast(GetCooldownTimeRemaining(CooldownTag));
	}
}

float UWaitCooldownChange::GetCooldownTimeRemaining(const FGameplayTag& InCooldownTag) const
{
	if (AbilitySystemComponent)
	{
		const FGameplayEffectQuery GameplayEffectQuery = FGameplayEffectQuery::MakeQuery_MatchAllOwningTags(CooldownTag.GetSingleTagContainer());
		TArray<float> TimesRemaining = AbilitySystemComponent->GetActiveEffectsTimeRemaining(GameplayEffectQuery);
		if (TimesRemaining.Num() > 0)
		{
			TimesRemaining.Sort();
		}
		return TimesRemaining.Last();
	}

	return 0.f;	
}
