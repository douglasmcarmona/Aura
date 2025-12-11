// Gameplay Ability System Course - Aura


#include "AbilitySystem/AsyncTasks/WaitAbilityActiveStatusChange.h"

#include "AbilitySystemComponent.h"

UWaitAbilityActiveStatusChange* UWaitAbilityActiveStatusChange::WaitAbilityActiveStatusChange(
	UAbilitySystemComponent* AbilitySystemComponent, const FGameplayTag& InAbilityTag)
{
	UWaitAbilityActiveStatusChange* WaitAbilityActiveStatusChange = NewObject<UWaitAbilityActiveStatusChange>();

	if (!IsValid(AbilitySystemComponent) || !InAbilityTag.IsValid())
	{
		WaitAbilityActiveStatusChange->EndTask();
		return nullptr;
	}

	WaitAbilityActiveStatusChange->AbilitySystemComponent = AbilitySystemComponent;
	WaitAbilityActiveStatusChange->AbilityTag = InAbilityTag;
	WaitAbilityActiveStatusChange->AbilitySystemComponent->
		RegisterGameplayTagEvent(InAbilityTag, EGameplayTagEventType::NewOrRemoved)
		.AddUObject(WaitAbilityActiveStatusChange, &UWaitAbilityActiveStatusChange::AbilityActiveStatusChanged);
	return WaitAbilityActiveStatusChange;	
}

void UWaitAbilityActiveStatusChange::EndTask()
{
	if (IsValid(AbilitySystemComponent))
	{
		AbilitySystemComponent->RegisterGameplayTagEvent(AbilityTag, EGameplayTagEventType::NewOrRemoved).RemoveAll(this);
	}
	
	SetReadyToDestroy();
	MarkAsGarbage();
}

void UWaitAbilityActiveStatusChange::AbilityActiveStatusChanged(const FGameplayTag InAbilityTag, int32 NewCount) const
{
	AbilityStatusChanged.Broadcast(NewCount > 0);
}
