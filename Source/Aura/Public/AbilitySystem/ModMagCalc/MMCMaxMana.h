// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMCMaxMana.generated.h"

/**
 * Custom calculation for MaxMana attribute value, obtained by the formula: \n * 
 * MaxMana = 50 + 2.5I + 15L, where \n
 * 
 * - I = Intelligence attribute value \n
 * - L = The character's level
 */
UCLASS()
class AURA_API UMMCMaxMana : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:
	UMMCMaxMana();
	/** UGameplayModMagnitudeCalculation override */
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

private:
	/** Intelligence attribute */
	FGameplayEffectAttributeCaptureDefinition IntelligenceDef;
	
};
