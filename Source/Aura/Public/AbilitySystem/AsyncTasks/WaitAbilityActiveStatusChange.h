// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "WaitAbilityActiveStatusChange.generated.h"

/**
 * Fires off blueprint logic when the ability has been activated or deactivated
 * @param bActivatedDeactivated(bool) True if the ability has been activated. False if it has been deactivated
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityActiveStatusChanged, bool, bActivatedDeactivated);

class UAbilitySystemComponent;

/**
 * Custom asynchronous task created to execute further logic in response to an ability being activated or deactivated
 */
UCLASS(BlueprintType, meta = (ExposedAsyncProxy = "AsyncTask"))
class AURA_API UWaitAbilityActiveStatusChange : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	/**
	 * This task's factory function. Creates a blueprint callable function on blueprints
	 * @param AbilitySystemComponent The AbilitySystemComponent the ability GameplayTag is granted to / removed from
	 * @param InAbilityTag The GameplayTag which identifies the ability's active status updates this task is responding to
	 * @return This task
	 */
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"))
	static UWaitAbilityActiveStatusChange* WaitAbilityActiveStatusChange(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayTag& InAbilityTag);

	/**
	 * Safely unbinds delegates, ends and destroys this task
	 */
	UFUNCTION(BlueprintCallable)
	void EndTask();
	
	UPROPERTY(BlueprintAssignable)
	FOnAbilityActiveStatusChanged AbilityStatusChanged;

protected:
	/**
	 * (UAbilitySystemComponent::RegisterGameplayTagEvent callback) Called when the ability's GameplayTag is granted or
	 * removed
	 * @param InAbilityTag The GameplayTag which identifies the ability being evaluated 
	 * @param NewCount How many of this ability GameplayTag the AbilitySystemComponent has now.
	 */
	void AbilityActiveStatusChanged(const FGameplayTag InAbilityTag, int32 NewCount) const;

	/** This task's AbilitySystemComponent reference. The delegates are broadcast when this object receives updates in its GameplayTag container */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	/** The ability GameplayTag this task is responding to. The delegates are broadcast when this tag is granted to
	 * (or removed from) the AbilitySystemComponent */
	FGameplayTag AbilityTag;
};
