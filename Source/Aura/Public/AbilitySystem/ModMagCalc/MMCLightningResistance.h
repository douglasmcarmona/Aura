// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMCLightningResistance.generated.h"

/**
 * Custom calculation for LightningResistance attribute value obtained by the formula: \n 
 * Aa + Ii + Nn, where:
 * 
 * A = Armor attribute value\n
 * I = Intelligence attribute value\n
 * N = Number of available lightning spells the target currently has
 *
 * a = Armor attribute coefficient (scaled by character's level) \n
 * i = Intelligence attribute coefficient  (scaled by character's level) \n
 * n = Lightning spell count coefficient (scaled by character's level) 
 */
UCLASS()
class AURA_API UMMCLightningResistance : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UMMCLightningResistance();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

protected:
	/** Armor attribute */
	FGameplayEffectAttributeCaptureDefinition ArmorDef;
	/** Intelligence attribute */
	FGameplayEffectAttributeCaptureDefinition IntelligenceDef;
};
