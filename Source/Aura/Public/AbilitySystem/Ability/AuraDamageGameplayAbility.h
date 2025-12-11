// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/AuraGameplayAbility.h"
#include "AbilitySystem/AuraAbilitySystemTypes.h"
#include "AuraDamageGameplayAbility.generated.h"

class UGameplayEffect;

/**
 * Subtype of GameplayAbility capable of causing damage to targets through the Damage GameplayEffect. Also contains the data
 * needed to set up and apply debuffs
 */
UCLASS()
class AURA_API UAuraDamageGameplayAbility : public UAuraGameplayAbility
{
	GENERATED_BODY()

public:
	/**
	 * Handy function to get the description text section that says the base damage value the ability causes to targets
	 * @param Level The level of the ability
	 * @param AbilitySystemComponent The AbilitySystemComponent at the given context
	 * @return Formatted text with the ability's damage type and value 
	 */
	UFUNCTION(BlueprintPure)
	FString GetDamageText(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) const;
	
	/**
	 * Handy function to get the ability's damage value at a given level
	 * @param AbilityLevel The ability's current level
	 * @param AbilitySystemComponent The AbilitySystemComponent at the given context
	 * @return The amount of damage the ability causes at that level
	 */
	UFUNCTION(BlueprintPure)
	float GetDamageAtLevel(const float AbilityLevel, UAbilitySystemComponent* AbilitySystemComponent) const;

	/**
	 * Handy function to create the structure which carries data over to the damage GameplayEffect application pipeline 
	 * @param TargetActor The actor suffering the damage
	 * @return The structured filled up with damage data set on the ability
	 */
	UFUNCTION(BlueprintPure)
	FDamageEffectParams MakeDamageEffectParamsFromClassDefaults(AActor* TargetActor = nullptr) const;

	/** The Gameplay tag which identifies the type of damage this ability causes to targets */
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	FGameplayTag MainDamageType;

	/** The amount of damage the ability causes. Base value used in damage calculation */
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	FScalableFloat MainDamageValue;

protected:
	/** The damage GameplayEffect setup */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	/** Chance (roughly 0-100%) the ability has of applying a debuff when the damage effect resolves */
	UPROPERTY(EditDefaultsOnly, Category = "Damage|Debuff")
	float DebuffChance = 20.f;

	/** The damage caused by a debuff, when successfully applied. Always normal hits (cannot be blocked or critical) */
	UPROPERTY(EditDefaultsOnly, Category = "Damage|Debuff")
	float DebuffDamage = 5.f;

	/** How often a debuff has its effect felt by targets. */
	UPROPERTY(EditDefaultsOnly, Category = "Damage|Debuff")
	float DebuffFrequency =  1.f;

	/** How long the debuff lasts on the target */
	UPROPERTY(EditDefaultsOnly, Category = "Damage|Debuff")
	float DebuffDuration = 5.f;

	/** The force applied to the target in case the damage caused by the ability is fatal */
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	float DeathImpulseMagnitude = 60.f;

	/** The force that can be applied to the target when the ability causes damage */
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	float KnockbackMagnitude = 250.f;

	/** Chance (roughly 0-100%) the ability has of knocking targets back when hit */
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	float KnockbackChance = 0.f;

	/** Used in damage calculation. Represents a percentage of the CriticalHitDamage attribute the ability gains as bonus damage
	 * when it critically hits the target
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Damage")
	float CriticalDamageFactor = 1;

	/** True if the ability is capable of causing damage within an area of effect. False, if only causes damage to the target hit */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Damage")
	bool bIsRadialDamage = false;

	/** Other targets must be up to this distance away from the damage epicenter (impact point) to receive full damage as well */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Damage")
	float RadialDamageInnerRadius = 0.f;

	/** Other targets must be up to this distance away from the damage epicenter (impact point) to receive any damage as well */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Damage")
	float RadialDamageOuterRadius = 0.f;

private:
	/**
	 * Handy function to get the description text that says the ability's damage type
	 * @param DamageTypeTag The GameplayTag which identifies the damage type
	 * @return String representation of the DamageType tag's last category
	 */
	FString GetDamageTypeString(const FGameplayTag& DamageTypeTag) const;
};
