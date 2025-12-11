// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SaveInterface.generated.h"

UINTERFACE(MinimalAPI)
class USaveInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * interface to provide functionality regarding the game saving progress mechanic
 */
class AURA_API ISaveInterface
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	bool ShouldLoadTransform() const;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void LoadActor();
};
