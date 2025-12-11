// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMCArcaneResistance.generated.h"

/**
 * Custom calculation for ArcaneResistance attribute value obtained by the formula: \n 
 * Aa + Ii + Nn, where:
 * 
 * A = Armor attribute value\n
 * I = Intelligence attribute value\n
 * N = Number of available arcane spells the target currently has
 *
 * a = Armor attribute coefficient (scaled by character's level) \n
 * i = Intelligence attribute coefficient  (scaled by character's level) \n
 * n = Arcane spell count coefficient (scaled by character's level) 
 */
UCLASS()
class AURA_API UMMCArcaneResistance : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UMMCArcaneResistance();
	/** UGameplayEffectExecutionCalculation override */
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

protected:
	/** Armor attribute */
	FGameplayEffectAttributeCaptureDefinition ArmorDef;
	/** Intelligence attribute */
	FGameplayEffectAttributeCaptureDefinition IntelligenceDef;
};
