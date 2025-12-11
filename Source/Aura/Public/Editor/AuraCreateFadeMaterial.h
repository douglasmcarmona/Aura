// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AssetActionUtility.h"
#include "AuraCreateFadeMaterial.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UAuraCreateFadeMaterial : public UAssetActionUtility
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable)
	void Execute();
	
};
