// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/AuraWidgetController.h"
#include "AttributeMenuWidgetController.generated.h"

class UAttributeInfo;
struct FAuraAttributeInfo;
struct FGameplayTag;

/**
 * Sends data related to the player's attributes to be shown on the AttributeMenu widget
 * @param Info(FAuraAttributeInfo) The attribute data 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributeInfoRequestedSignature, const FAuraAttributeInfo&, Info);

/**
 * WidgetController specialization responsible for serving the AttributeMenu widget, where the player can check and upgrade
 * their attributes. Only the primary attributes may be changed. Secondary attributes are calculated through modifiers
 * that take the primary attributes into account
 */
UCLASS(Blueprintable)
class AURA_API UAttributeMenuWidgetController : public UAuraWidgetController
{
	GENERATED_BODY()

public:
	/* AuraWidgetController override */
	virtual void BroadcastInitialValues() override;
	/* AuraWidgetController override */
	virtual void BindCallbacksToDependencies() override;

	/**
	 * Starts the attribute upgrade pipeline. Responds to a button click on the AttributeMenu widget
	 * @param AttributeTag The GameplayTag whidh identifies the attribute being upgraded 
	 */
	UFUNCTION(BlueprintCallable)
	void UpgradeAttribute(const FGameplayTag& AttributeTag);

	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeInfoRequestedSignature OnAttributeInfoRequested;	

	UPROPERTY(BlueprintAssignable, Category = "PlayerStats|Attributes")
	FOnPlayerStatChangedSignature OnAttributePointsChangedDelegate;

protected:
	/** The attribute DataAsset */
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAttributeInfo> AttributeInfo;

private:
	/**
	 * Updates the attribute data on the widget when that data changed
	 * @param Info The attribute data
	 */
	void BroadcastAttributeInfo(FAuraAttributeInfo Info) const;

};
