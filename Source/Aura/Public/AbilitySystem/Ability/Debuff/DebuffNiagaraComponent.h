// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NiagaraComponent.h"
#include "DebuffNiagaraComponent.generated.h"

/**
 * Handles visual effects to be displayed when the owning character is successfully affected by a debuff
 */
UCLASS()
class AURA_API UDebuffNiagaraComponent : public UNiagaraComponent
{
	GENERATED_BODY()

public:
	UDebuffNiagaraComponent();

	/**
	 * (UAbilitySystemComponent::RegisterGameplayTagEvent callback) Called when the character receives the debuff tag
	 * (in other words, the debuff was applied)
	 * @param CallbackTag The GameplayTag which identifies the debuff applied
	 * @param NewCount How many of this tag the ASC now contains
	 */
	void DebuffTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

	/**
	 * (ICombatInterface::OnDeath callback) Handles what happens with this component when the owning character dies
	 * @param DeadActor The character that was killed
	 */
	UFUNCTION()
	void OnOwnerDeath(AActor* DeadActor);

	/** The GameplayTag which identifies the debuff this component handles visual feedback of */
	UPROPERTY()
	FGameplayTag DebuffTag;

	/** The sound effect which complements this visual effect */
	UPROPERTY(EditAnywhere, Category="Niagara|Sounds")
	TObjectPtr<USoundBase> DebuffSound;

protected:
	virtual void BeginPlay() override;

	/** Handles this effect's sound when played */
	UPROPERTY()
	UAudioComponent* DebuffSoundComponent;
	
};
