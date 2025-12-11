// Gameplay Ability System Course - Aura


#include "AbilitySystem/ModMagCalc/MMCPhysicalResistance.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/HelperMacros.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"
#include "AuraGameplayTags.h"
#include "AbilitySystemBlueprintLibrary.h"

UMMCPhysicalResistance::UMMCPhysicalResistance()
{
	ArmorDef.AttributeToCapture = UAuraAttributeSet::GetArmorAttribute();
	ArmorDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	ArmorDef.bSnapshot = false;

	ResilienceDef.AttributeToCapture = UAuraAttributeSet::GetResilienceAttribute();
	ResilienceDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	ResilienceDef.bSnapshot = false;
}

float UMMCPhysicalResistance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	CREATE_EVALUATION_PARAMETERS(Spec);

	float Armor = 0.f;
	GetCapturedAttributeMagnitude(ArmorDef, Spec, EvaluationParams, Armor);
	Armor = FMath::Max(0.f, Armor);

	float Resilience = 0.f;
	GetCapturedAttributeMagnitude(ResilienceDef, Spec, EvaluationParams, Resilience);
	Resilience = FMath::Max(0.f, Resilience);

	AActor* TargetActor = Cast<AActor>(Spec.GetContext().GetSourceObject());
	float Level = ICombatInterface::Execute_GetCharacterLevel(TargetActor);

	UAuraAbilitySystemComponent* TargetASC = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor));
	const int32 PhysicalSpellCount = TargetASC->GetSpellCountByDamageTypeTag(FAuraGameplayTags::Get().Damage_Physical);

	const UCurveTable* Coefficients = UAuraAbilitySystemFunctionLibrary::GetCharacterRoleInfo(TargetActor)->ResistanceCalculationCoefficients;
	const float ArmorCoef = Coefficients->FindCurve(FName("Armor"), FString())->Eval(Level);
	const float ResilienceCoef = Coefficients->FindCurve(FName("Resilience"), FString())->Eval(Level);
	const float SpellCoef = Coefficients->FindCurve(FName("SpellCount"), FString())->Eval(Level);

	const float PhysicalResistance = Armor * ArmorCoef + Resilience * ResilienceCoef + PhysicalSpellCount * SpellCoef;
	return PhysicalResistance;
}
