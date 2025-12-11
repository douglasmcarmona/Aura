// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AuraWidgetController.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;
class AAuraPlayerController;
class AAuraPlayerState;
class UAuraAbilitySystemComponent;
class UAuraAttributeSet;
class UAbilityInfo;

/**
 * Sends FAuraAbilityInfo structures to widgets when found, so they can handle showing that data, depending on the context
 * @param Info The FAuraAbilityInfo struct reference
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAbilityInfoSignature, const FAuraAbilityInfo&, Info);

/**
 * Sends the updated value of a PlayerState property when changed
 * @param Value (int32) The new value of the property
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerStatChangedSignature, int32, Value);

/**
 * Handy structure used to receive valid values to initialize the controller's properties 
 */
USTRUCT(BlueprintType)
struct FWidgetControllerParams
{
	GENERATED_BODY()

	FWidgetControllerParams() {}

	FWidgetControllerParams(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS) : 
		PlayerController(PC), PlayerState(PS), AbilitySystemComponent(ASC), AttributeSet(AS)
	{}

	/** Used to initialize the WidgetController's PlayerController property */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<APlayerController> PlayerController;

	/** Used to initialize the WidgetController's PlayerState property */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<APlayerState> PlayerState;

	/** Used to initialize the WidgetController's AbilitySystemComponent property */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	/** Used to initialize the WidgetController's AttributeSet property */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAttributeSet> AttributeSet;

};

/**
 * Base class for all controllers responsible for supplying data to the widgets. Technically, anything can supply data
 * to the widgets (as long as it gives them a way to access the data needed). However, this class works as a suggested place to
 * handle this communication, so that other non-UI related classes can be relieved from that specific responsibility
 *
 * In our MVC architecture, this is the base class for all Controller classes.
 */
UCLASS()
class AURA_API UAuraWidgetController : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Handy function to initialize the WidgetController's properties
	 * @param WCParams The structure which contains valid initialization values
	 */
	UFUNCTION(BlueprintCallable)
	void SetWidgetControllerParams(const FWidgetControllerParams& WCParams);

	/**
	 * WidgetController subclasses should override this to send the widgets the values to be shown when the game starts
	 */
	UFUNCTION(BlueprintCallable)	
	virtual void BroadcastInitialValues() {}

	/**
	 * WidgetController subclasses should override this to configure the logic behind sending data to widgets
	 */
	virtual void BindCallbacksToDependencies() {}	

	UPROPERTY(BlueprintAssignable, Category = "GAS|Abilities")
	FAbilityInfoSignature AbilityInfoDelegate;

protected:
	/**
	 * Gets a valid reference to the PlayerController property cast to our custom implementation
	 * @return Our custom PlayerController object
	 */
	UFUNCTION(BlueprintPure)
	AAuraPlayerController* GetAuraPC();

	/**
	 * Gets a valid reference to the PlayerState property cast to our custom implementation
	 * @return Our custom PlayerState object
	 */
	UFUNCTION(BlueprintPure)
	AAuraPlayerState* GetAuraPS();

	/**
	 * Gets a valid reference to the AbilitySystemComponent property cast to our custom implementation
	 * @return Our custom AbilitySystemComponent object
	 */
	UFUNCTION(BlueprintPure)
	UAuraAbilitySystemComponent* GetAuraASC();

	/**
	 * Gets a valid reference to the AttributeSet property cast to our custom implementation
	 * @return Our custom AttributeSet object
	 */
	UFUNCTION(BlueprintPure)
	UAuraAttributeSet* GetAuraAS();

	/**
	 * Sends all relevant data retrieved from the ability DataAsset
	 */
	void BroadcastAbilityInfo();

	/** The PlayerController object */
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<APlayerController> PlayerController;

	/** The PlayerState object */
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<APlayerState> PlayerState;

	/** The AbilitySystemComponent object */
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	/** The AttributeSet object */
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UAttributeSet> AttributeSet;

	/** Handy property that holds a reference to our custom PlayerController object */
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<AAuraPlayerController> AuraPlayerController;

	/** Handy property that holds a reference to our custom PlayerState object */
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<AAuraPlayerState> AuraPlayerState;

	/** Handy property that holds a reference to our custom AbilitySystemComponent object */
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UAuraAbilitySystemComponent> AuraAbilitySystemComponent;

	/** Handy property that holds a reference to our custom AttributeSet object */
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UAuraAttributeSet> AuraAttributeSet;

	/** Reference to our ability DataAsset */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Widget Data")
	TObjectPtr<UAbilityInfo> AbilityInfo;
};
