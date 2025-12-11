// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AuraUserWidget.generated.h"

/**
 * The base class for most of the widgets created in the game's UI system. Designed to allow widgets to have a reference
 * to the WidgetController they depend on to get all data to be shown to the player.
 *
 * In our MVC architecture, this is the base class for all View classes. Their specific functionalities should be implemented
 * in blueprints
 */

UCLASS()
class AURA_API UAuraUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/**
	 * Assigns its widget controller to a valid object received as input
	 * @param InWidgetController The widget controller to be used by the widget
	 */
	UFUNCTION(BlueprintCallable)
	void SetWidgetController(UObject* InWidgetController);

	/** The Controller class responsible for handling all data the widget shows. Provided that the class is capable of
	 * sending data to be consumed by the widgets, it can virtually be anything */
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UObject> WidgetController;

protected:
	/**
	 * Informs the widget that its widget controller object is now valid. From this point on, the widget can properly
	 * interact with the player, showing the valid data
	 */
	UFUNCTION(BlueprintImplementableEvent)
	void WidgetControllerSet();
};
