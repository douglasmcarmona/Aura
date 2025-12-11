// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMCFireResistance.generated.h"
/**
 * Custom calculation for FireResistance attribute value obtained by the formula: \n 
 * Aa + Ii + Nn, where:
 * 
 * A = Armor attribute value\n
 * I = Intelligence attribute value\n
 * N = Number of available fire spells the target currently has
 *
 * a = Armor attribute coefficient (scaled by character's level) \n
 * i = Intelligence attribute coefficient  (scaled by character's level) \n
 * n = Fire spell count coefficient (scaled by character's level) 
 */
UCLASS()
class AURA_API UMMCFireResistance : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UMMCFireResistance();
	/** UGameplayEffectExecutionCalculation override */
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

protected:
	/** Armor attribute */
	FGameplayEffectAttributeCaptureDefinition ArmorDef;
	/** Intelligence attribute */
	FGameplayEffectAttributeCaptureDefinition IntelligenceDef;
};
