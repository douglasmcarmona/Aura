// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/AuraGameplayAbility.h"
#include "AuraPassiveAbility.generated.h"

/**
 * Base class for passive abilities. Passive abilities are automatically activated when equipped and remain that
 * way until unequipped.
 *
 * Some abilities are related to gameplay mechanics, and their activation is not controlled by the player
 */
UCLASS()
class AURA_API UAuraPassiveAbility : public UAuraGameplayAbility
{
	GENERATED_BODY()

public:
	/** GameplayAbility override */
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	/**
	 * (UAuraAbilitySystemComponent::OnPassiveAbilityDeactivation callback) Deactivates the ability
	 * @param AbilityTag The GameplayTag which identifies the passive ability being deactivated
	 */
	UFUNCTION()
	void DeactivationReceived(const FGameplayTag& AbilityTag);
};
