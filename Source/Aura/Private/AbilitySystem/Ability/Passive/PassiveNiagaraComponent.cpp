// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/Passive/PassiveNiagaraComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"

UPassiveNiagaraComponent::UPassiveNiagaraComponent()
{
	bAutoActivate = false;
}

void UPassiveNiagaraComponent::BeginPlay()
{
	Super::BeginPlay();
	if (UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent((GetOwner()))))
	{
		AuraASC->OnPassiveSpellActiveStatusChanged.AddUObject(this, &UPassiveNiagaraComponent::OnPassiveSpellActiveStatusChanged);
		if (AuraASC->bStartupAbilitiesGiven
			&& AuraASC->GetAbilityStatusTagFromAbilityTag(PassivelSpellTag).MatchesTagExact(FAuraGameplayTags::Get().Abilities_Status_Equipped))
		{
			Activate();
		}
	}
	else if (ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetOwner()))
	{
		CombatInterface->GetOnASCRegisteredDelegate().AddLambda([this](UAbilitySystemComponent* ASC)
		{
			if (UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(ASC))
			{
				AuraASC->OnPassiveSpellActiveStatusChanged.AddUObject(this, &UPassiveNiagaraComponent::OnPassiveSpellActiveStatusChanged);
				if (AuraASC->bStartupAbilitiesGiven
			&& AuraASC->GetAbilityStatusTagFromAbilityTag(PassivelSpellTag).MatchesTagExact(FAuraGameplayTags::Get().Abilities_Status_Equipped))
				{
					Activate();
				}
			}
		});
	}	
}

void UPassiveNiagaraComponent::OnPassiveSpellActiveStatusChanged(const FGameplayTag& AbilityTag, const bool bActivateDeactivate)
{
	if (!AbilityTag.MatchesTagExact(PassivelSpellTag)) return;

	if (bActivateDeactivate && !IsActive())
	{
		Activate();
	}
	else if (!bActivateDeactivate)
	{
		Deactivate();
	}
}
