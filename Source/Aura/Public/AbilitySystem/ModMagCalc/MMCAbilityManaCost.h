// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMCAbilityManaCost.generated.h"

/**
 * Custom calculation class responsible for get the effective ability cost magnitude to be used when applying the cost
 * GameplayEffect upon its commit. Takes the ability level and the player level into account
 */
UCLASS()
class AURA_API UMMCAbilityManaCost : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

	//UGameplayModMagnitudeCalculation override
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override; 
};
