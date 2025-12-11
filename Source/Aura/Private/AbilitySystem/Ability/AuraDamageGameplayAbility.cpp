// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/AuraDamageGameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"

FString UAuraDamageGameplayAbility::GetDamageText(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) const
{	
	return FString::Printf(TEXT("<Damage>%.1f</><Default> %s damage</>"), GetDamageAtLevel(Level, AbilitySystemComponent), *GetDamageTypeString(MainDamageType));	
}

float UAuraDamageGameplayAbility::GetDamageAtLevel(const float AbilityLevel, UAbilitySystemComponent* AbilitySystemComponent) const
{	
	AActor* AvatarActor = nullptr;
	if (AbilitySystemComponent)
	{
		AvatarActor = AbilitySystemComponent->GetAvatarActor();			
	}
	
	if (AvatarActor && AvatarActor->Implements<UCombatInterface>())
	{
		const float BaseDamage = MainDamageValue.GetValueAtLevel(ICombatInterface::Execute_GetCharacterLevel(AvatarActor));
		return BaseDamage * (.75f + .25f * AbilityLevel);
	}
	return -1.f;
}

FDamageEffectParams UAuraDamageGameplayAbility::MakeDamageEffectParamsFromClassDefaults(AActor* TargetActor) const
{
	FDamageEffectParams DamageEffectParams;
	DamageEffectParams.WorldContextObject = GetAvatarActorFromActorInfo();
	DamageEffectParams.DamageGameplayEffectClass = DamageEffectClass;
	DamageEffectParams.SourceAbilitySystemComponent = GetAbilitySystemComponentFromActorInfo();
	DamageEffectParams.TargetAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	DamageEffectParams.BaseDamage = GetDamageAtLevel(GetAbilityLevel(), DamageEffectParams.SourceAbilitySystemComponent);
	DamageEffectParams.AbilityLevel = GetAbilityLevel();
	DamageEffectParams.DamageType = MainDamageType;
	DamageEffectParams.DebuffChance = DebuffChance;
	DamageEffectParams.DebuffDamage = DebuffDamage;
	DamageEffectParams.DebuffDuration = DebuffDuration;
	DamageEffectParams.DebuffFrequency = DebuffFrequency;
	DamageEffectParams.DeathImpulseMagnitude = DeathImpulseMagnitude;
	DamageEffectParams.KnockbackMagnitude = KnockbackMagnitude;
	DamageEffectParams.KnockbackChance = KnockbackChance;

	if (bIsRadialDamage)
	{
		DamageEffectParams.bIsRadialDamage = bIsRadialDamage;		
		DamageEffectParams.RadialDamageInnerRadius = RadialDamageInnerRadius;
		DamageEffectParams.RadialDamageOuterRadius = RadialDamageOuterRadius;
	}
	
	return DamageEffectParams;
}

FString UAuraDamageGameplayAbility::GetDamageTypeString(const FGameplayTag& DamageTypeTag) const
{
	FString DamageString;
	FString TypeString;
	DamageTypeTag.ToString().Split(TEXT("."), &DamageString, &TypeString);
	return TypeString.ToLower();
}
