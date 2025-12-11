// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "ActiveGameplayEffectHandle.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "WaitCooldownChange.generated.h"

struct FGameplayEffectSpec;
class UAbilitySystemComponent;

/**
 * Fires blueprint logic to notify blueprints that use this node about cooldown updates.
 *
 * - Cooldowns are started when the ability's owner is granted a cooldown GameplayTag through the cooldown GameplayEffect
 * - Cooldowns are ended when the ability's owner had an ability's cooldown tag removed
 * @param TimeRemaining(float) Time elapsed since the cooldown started 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCooldownChangedSignature, float, TimeRemaining);

/**
 * Custom asynchronous task created to handle abilities' cooldown logic.
 *
 * Cooldowns take effect on their corresponding abilities through a duration-based GameplayEffect, which is applied when
 * the ability calls its CommitCooldown function. When that happens, the ability's owner (AbilitySystemComponent) receives
 * a cooldown GameplayTag. Then this task's action is fired off, allowing the blueprint logic that follows to be executed.
 * The task is also capable of passing on the cooldown time to said blueprints, which corresponds to the duration-based
 * GameplayEffect duration, and of notifying them when the cooldown ends, as well.
 * 
 * Technically, the cooldown duration is obtained by UI widgets, which then show the cooldown progress to the player.
 */
UCLASS(BlueprintType, meta = (ExposedAsyncProxy = "AsyncTask"))
class AURA_API UWaitCooldownChange : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	/**
	 * This task's factory function. Creates a blueprint callable function node on blueprints
	 * @param AbilitySystemComponent The AbilitySystemComponent which received (or had removed from it) the cooldown GameplayTag 
	 * @param InCooldownTag The GameplayTag which identifies the cooldown effect to be applied
	 * @return This task 
	 */
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"))
	static UWaitCooldownChange* WaitForCooldownChange(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayTag& InCooldownTag);

	/**
	 * Called to safely end and destroy this task. Unbinds its delegates.
	 */
	UFUNCTION(BlueprintCallable)
	void EndTask();

	/**
	 * Called when a spell is unequipped when its cooldown was still running. Interrupts the cooldown GameplayEffect
	 * @param InCooldownTag The GameplayTag which identifies the ability that was unequipped and have its cooldown interrupted
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure=false)
	void PauseCooldown(const FGameplayTag& InCooldownTag) const;

	/**
	 * Called when a spell is equipped. Applies the cooldown GameplayEffect, but its duration is updated to reflect the remaining
	 * time left in the cooldown before the spell was unequipped
	 * @param AbilityTag The GameplayTag which identifies the equipped spell (which should have its cooldown resumed)
	 * @param InCooldown The time remaining on its cooldown when it was unequipped
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure=false)
    void ResumeCooldown(const FGameplayTag& AbilityTag, const float InCooldown) const;

	/**
	 * Handy function to get the time remaining for the cooldown to end
	 * @param InCooldownTag The GameplayTag which identifies the running cooldown 
	 * @return The time left for this cooldown to end
	 */
	UFUNCTION(BlueprintCallable)
	float GetCooldownTimeRemaining(const FGameplayTag& InCooldownTag) const;
	
	UPROPERTY(BlueprintAssignable)
	FCooldownChangedSignature CooldownStarted;
	
	UPROPERTY(BlueprintAssignable)
	FCooldownChangedSignature CooldownEnded;

protected:
	/**
	 * (UAbilitySystemComponent::RegisterGameplayTagEvent callback) Called when a cooldown GameplayTag is added to or removed
	 * from the AbilitySystemComponent
	 * @param InCooldownTag The GameplayTag which identifies the cooldown to be handled
	 * @param NewCount How many of this GameplayTag the AbilitySystemComponent now has
	 */
	void CooldownChanged(const FGameplayTag InCooldownTag, int32 NewCount) const;

	/**
	 * (UAbilitySystemComponent::OnActiveGameplayEffectAddedDelegateToSelf callback) Called when the cooldown GameplayEffect
	 * is added 
	 * @param TargetASC The AbilitySystemComponent affected by the cooldown GameplayEffect 
	 * @param SpecApplied Specification of the added cooldown GameplayEffecct
	 * @param ActiveEffectHandle Handles the cooldown GameplayEffect execution
	 */
	void OnActiveEffectAdded(UAbilitySystemComponent* TargetASC, const FGameplayEffectSpec& SpecApplied, FActiveGameplayEffectHandle ActiveEffectHandle) const;

	/** This task's AbilitySystemComponent reference. The delegates are broadcast when this object receives updates in its GameplayTag container */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	/** The cooldown GameplayTag this task is responding to. The delegates are broadcast when this tag is granted to
	 * (or removed from) the AbilitySystemComponent */
	FGameplayTag CooldownTag;	
};
