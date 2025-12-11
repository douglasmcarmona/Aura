// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NiagaraComponent.h"
#include "PassiveNiagaraComponent.generated.h"

/**
 * Handles the visual effects to be displayed when the player equips and activates a passive ability  
 */
UCLASS()
class AURA_API UPassiveNiagaraComponent : public UNiagaraComponent
{
	GENERATED_BODY()

public:
	UPassiveNiagaraComponent();

	/** The GameplayTag which identifies the passive spell this component handles effects of */
	UPROPERTY(EditDefaultsOnly, Category="GAS")
	FGameplayTag PassivelSpellTag;

protected:
	virtual void BeginPlay() override;

	/**
	 * (UAuraAbilitySystemComponent::OnPassiveSpellActiveStatusChanged callback) Activates or deactivates the visual effect
	 * when the passive spell has its active status changed
	 * @param AbilityTag The GameplayTag which identifies the passive ability
	 * @param bActivateDeactivate True if the ability was activated. False if it was deactivated
	 */
	void OnPassiveSpellActiveStatusChanged(const FGameplayTag& AbilityTag, const bool bActivateDeactivate);	
	
};
