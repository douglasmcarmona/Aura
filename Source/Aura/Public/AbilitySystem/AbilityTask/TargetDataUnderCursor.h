// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "TargetDataUnderCursor.generated.h"

/**
 * Call bound functions when Target Data is properly set
 * @param DataHandle The Data structure containing all pertinent data (that is, the cursor data)
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCursorTargetDataSignature, const FGameplayAbilityTargetDataHandle&, DataHandle);

/**
 * Custom ability task responsible for getting the data related to the mouse cursor and sending it to the server. Used mainly
 * by abilities that rely on targeted enemies to work
 */
UCLASS()
class AURA_API UTargetDataUnderCursor : public UAbilityTask
{
	GENERATED_BODY()

public:
	/**
	 * The factory function that allows this task to be activated by abilities within the event graph
	 * @param OwningAbility The ability using this task
	 * @return An instance of this task
	 */
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", 
		meta = (HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "true", DisplayName = "TargetDataUnderCursor"))
	static UTargetDataUnderCursor* CreateTargetDataUnderCursor(UGameplayAbility* OwningAbility);

	// See FCursorTargetDataSignature
	UPROPERTY(BlueprintAssignable)
	FCursorTargetDataSignature ValidData;

private:

	// GameplayTask override
	virtual void Activate() override;

	/**
	 * The client-side function that fills in the TargetData and sends it to the server
	 */
	void SendCursorData() const;

	/**
	 * (UAbilitySystemComponent::CallReplicatedTargetDataDelegatesIfSet callback) Handles behavior when a valid TargetData
	 * is received
	 * @param DataHandle The TargetData filled up by the client 
	 * @param ActivationTag The GameplayTag related to the activation of the task
	 */
	void OnTargetDataReplicatedCallback(const FGameplayAbilityTargetDataHandle& DataHandle, FGameplayTag ActivationTag);
};
