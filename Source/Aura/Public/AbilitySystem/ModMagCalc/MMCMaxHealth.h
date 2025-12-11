// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMCMaxHealth.generated.h"

/**
 * Custom calculation for MaxHealth attribute value, obtained by the formula:
 * MaxHealth = 80 + 2.5V + 10L, where
 * - V = Vigor attribute value
 * - L = Character's level
 */
UCLASS()
class AURA_API UMMCMaxHealth : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UMMCMaxHealth();
	/** UGameplayModMagnitudeCalculation override*/
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

private:
	/** Vigor attribute. Used to get the actual MaxHealth value */
	FGameplayEffectAttributeCaptureDefinition VigorDef;
};
