// Gameplay Ability System Course - Aura

#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "AbilitySystem/Data/AttributeInfo.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Player/AuraPlayerState.h"

void UAttributeMenuWidgetController::BroadcastInitialValues()
{
	for (FAuraAttributeInfo& Info : AttributeInfo.Get()->AttributeInformation)
	{
		BroadcastAttributeInfo(Info);
	}
	
	AAuraPlayerState* AuraPS = CastChecked<AAuraPlayerState>(PlayerState);
	OnAttributePointsChangedDelegate.Broadcast(AuraPS->GetAttributePoints());
}

void UAttributeMenuWidgetController::BindCallbacksToDependencies()
{
	check(AttributeInfo);
	for (auto& Info : AttributeInfo.Get()->AttributeInformation)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Info.AttributeStruct).AddLambda(
			[this, Info](const FOnAttributeChangeData& Data) {
				BroadcastAttributeInfo(Info);
			}
		);
	}
	AAuraPlayerState* AuraPS = CastChecked<AAuraPlayerState>(PlayerState);
	AuraPS->OnAttributePointsChanged.AddLambda([this](int32 Points)
	{
		OnAttributePointsChangedDelegate.Broadcast(Points);
	});
}

void UAttributeMenuWidgetController::UpgradeAttribute(const FGameplayTag& AttributeTag)
{
	UAuraAbilitySystemComponent* AuraASC = CastChecked<UAuraAbilitySystemComponent>(AbilitySystemComponent);
	AuraASC->UpgradeAttribute(AttributeTag);	
}

void UAttributeMenuWidgetController::BroadcastAttributeInfo(FAuraAttributeInfo Info) const
{
	if (Info.AttributeStruct.IsValid())
	{
		Info.AttributeValue = Info.AttributeStruct.GetNumericValue(AttributeSet);
		OnAttributeInfoRequested.Broadcast(Info);
	}
}
