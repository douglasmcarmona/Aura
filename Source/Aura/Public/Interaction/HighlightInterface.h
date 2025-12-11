// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HighlightInterface.generated.h"


UINTERFACE(MinimalAPI, BlueprintType)
class UHighlightInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface used to handle the highlight effect.
 * Basically, any actor class that implements this interface can be highlighted in the world.
 *
 * This is achieved by a post-processing volume placed in the world and configured to use the PP_Highlight material
 */
class AURA_API IHighlightInterface
{
	GENERATED_BODY()
	
public:
	/**
	 * Highlights the actor
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void HighlightActor();

	/**
	 * Unhighlights the actor
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void UnhighlightActor();

	/**
	 * Function that overrides the player's destination to autorun to when interacting with a highlighted actor
	 * (i.e., to make the player go to a specific point on a checkpoint, taking its mesh geometry into account)
	 * @param OutDestination The actual destination the player will move to
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void SetMoveToLocation(FVector& OutDestination);
};
