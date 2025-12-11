// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "AuraAssetManager.generated.h"

/**
 * Our custom AssetManager class. Used mainly to start up our native GameplayTags list.
 */
UCLASS()
class AURA_API UAuraAssetManager : public UAssetManager
{
	GENERATED_BODY()

public:
	/**
	 * Accesses the one and only instance of the AssetManager
	 * @return The reference to this class' only instance
	 */
	static const UAuraAssetManager& Get();

protected:
	// AssetManager override
	virtual void StartInitialLoading();	
};
