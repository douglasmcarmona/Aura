// Gameplay Ability System Course - Aura


#include "AbilitySystem/ModMagCalc/MMCAbilityManaCost.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/Ability/AuraGameplayAbility.h"

float UMMCAbilityManaCost::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const FGameplayTagContainer SourceTags = Spec.CapturedSourceTags.GetSpecTags();
	FGameplayTag AbilityTag;

	for (const FGameplayTag& SourceTag : SourceTags)
	{
		if (SourceTag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Abilities"))))
		{
			AbilityTag = SourceTag;
			break;
		}
	}

	UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(Spec.GetContext().GetInstigatorAbilitySystemComponent());

	const FGameplayAbilitySpec* AbilitySpec = AuraASC->GetSpecFromAbilityTag(AbilityTag);
	if (!AbilitySpec) return -1.f;

	const UAuraGameplayAbility* Ability = Cast<UAuraGameplayAbility>(AbilitySpec->Ability);

	const float ManaCost = -Ability->GetManaCost(Spec.GetLevel(), AuraASC); 
	return ManaCost;
}
