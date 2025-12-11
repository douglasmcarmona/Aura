// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "ExecCalcDamage.generated.h"

/**
 * The Damage GameplayEffect calculation execution. This is where ability base damage values and attribute values are used
 * altogether to determine how much health will be subtracted from targets when the effect resolves.
 */
UCLASS()
class AURA_API UExecCalcDamage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()

public:
	UExecCalcDamage();
	/** UGameplayEffectExecutionCalculation override - gets all relevant values and performs the calculations */
	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

private:
	/**
	 * This is where damage mechanics evaluate if a debuff will be applied to the target or not. In that case, the damage
	 * data needed to apply the following debuff dynamic GameplayEffect is set up here as well
	 * @param Spec The damage GameplayEffect specification for this instance
	 * @param ExecutionParams Parameters for the damage calculation
	 * @param EvaluationParams Aggregated evaluation data used in damage calculation
	 */
	static void HandleDebuff(const FGameplayEffectSpec& Spec, const FGameplayEffectCustomExecutionParameters& ExecutionParams, const FAggregatorEvaluateParameters& EvaluationParams);
};
