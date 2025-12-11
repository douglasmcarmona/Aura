// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "AuraHUD.generated.h"

class UAuraUserWidget;
class UAbilitySystemComponent;
class UAttributeSet;
class UAuraWidgetController;
class UOverlayWidgetController;
class UAttributeMenuWidgetController;
class USpellMenuWidgetController;
struct FWidgetControllerParams;

/**
 * Custom HUD class. Configures the UI that the player will interact with. It's where the WidgetController objects that provide
 * data to the widgets are constructed. Any reference to the controllers will result in the objects on this class
 */
UCLASS()
class AURA_API AAuraHUD : public AHUD
{
	GENERATED_BODY()

public:
	/**
	 * Handy function to return the widget controller which serves the Overlay widget
	 * @param WCParams The struct reference that carries useful properties the controller can refer to
	 * @return A valid OverlayWidgetController object reference
	 */
	UOverlayWidgetController* GetOverlayWidgetController(const FWidgetControllerParams& WCParams);

	/**
	 * Handy function to return the widget controller which serves the AttributeMenu widget
	 * @param WCParams The struct reference that carries useful properties the controller can refer to
	 * @return A valid AttributeMenuWidgetController object reference
	 */
	UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const FWidgetControllerParams& WCParams);

	/**
	 * Handy function to return the widget controller which serves the SpellMenu widget
	 * @param WCParams The struct reference that carries useful properties the controller can refer to
	 * @return A valid SpellMenuWidgetController object reference
	 */
	USpellMenuWidgetController* GetSpellMenuWidgetController(const FWidgetControllerParams& WCParams);

	/**
	 * Creates the Overlay widget and adds it to the player's viewport. This is done here (natively) for the Overlay widget
	 * is added automatically when the game starts (without player interference)
	 * @param PC PlayerController object reference
	 * @param PS PlayerState object reference
	 * @param ASC AbilitySystemComponent object reference
	 * @param AS AttributeSet object reference
	 */
	void InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS);

	/** Constructed overlay widget */
	UPROPERTY()
	TObjectPtr<UAuraUserWidget> OverlayWidget;

private:
	/** The type of the overlay widget object */
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAuraUserWidget> OverlayWidgetClass;

	/** The actual OverlayWidgetController object */
	UPROPERTY()
	TObjectPtr<UOverlayWidgetController> OverlayWidgetController;

	/** The type of the OverlayWidgetController object */
	UPROPERTY(EditAnywhere, Category = "Widget Controller")
	TSubclassOf<UOverlayWidgetController> OverlayWidgetControllerClass;

	/** The actual AttributeMenuWidgetController object */
	UPROPERTY()
	TObjectPtr<UAttributeMenuWidgetController> AttributeMenuWidgetController;

	/** The type of the AttributeMenuWidgetController object */
	UPROPERTY(EditAnywhere, Category = "Widget Controller")
	TSubclassOf<UAttributeMenuWidgetController> AttributeMenuWidgetControllerClass;

	/** The actual SpellMenuWidgetController object */
	UPROPERTY()
	TObjectPtr<USpellMenuWidgetController> SpellMenuWidgetController;

	/** The type of the SpellMenuWidgetController object */
	UPROPERTY(EditAnywhere, Category = "Widget Controller")
	TSubclassOf<USpellMenuWidgetController> SpellMenuWidgetControllerClass;

};
