// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMCPhysicalResistance.generated.h"
/**
 * Custom calculation for PhysicalResistance attribute value obtained by the formula: \n 
 * Aa + Rr + Nn, where:
 * 
 * A = Armor attribute value\n
 * R = Resilience attribute value\n
 * N = Number of available physical spells the target currently has
 *
 * a = Armor attribute coefficient (scaled by character's level) \n
 * r = Resilience attribute coefficient  (scaled by character's level) \n
 * n = Physical spell count coefficient (scaled by character's level) 
 */
UCLASS()
class AURA_API UMMCPhysicalResistance : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:
	UMMCPhysicalResistance();
	/** UGameplayEffectExecutionCalculation override */
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

protected:
	/** Armor attribute */
	FGameplayEffectAttributeCaptureDefinition ArmorDef;
	/** Resilience attribute */
	FGameplayEffectAttributeCaptureDefinition ResilienceDef;	
};
