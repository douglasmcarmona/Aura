// Gameplay Ability System Course - Aura

#include "AbilitySystem/ModMagCalc/MMCLightningResistance.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/HelperMacros.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"
#include "AuraGameplayTags.h"
#include "AbilitySystemBlueprintLibrary.h"

UMMCLightningResistance::UMMCLightningResistance()
{
	ArmorDef.AttributeToCapture = UAuraAttributeSet::GetArmorAttribute();
	ArmorDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	ArmorDef.bSnapshot = false;

	IntelligenceDef.AttributeToCapture = UAuraAttributeSet::GetIntelligenceAttribute();
	IntelligenceDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	IntelligenceDef.bSnapshot = false;
}

float UMMCLightningResistance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	CREATE_EVALUATION_PARAMETERS(Spec);

	float Armor = 0.f;
	GetCapturedAttributeMagnitude(ArmorDef, Spec, EvaluationParams, Armor);
	Armor = FMath::Max(0.f, Armor);

	float Intelligence = 0.f;
	GetCapturedAttributeMagnitude(IntelligenceDef, Spec, EvaluationParams, Intelligence);
	Intelligence = FMath::Max(0.f, Intelligence);

	AActor* TargetActor = Cast<AActor>(Spec.GetContext().GetSourceObject());
	const float Level = ICombatInterface::Execute_GetCharacterLevel(TargetActor);

	UAuraAbilitySystemComponent* TargetASC = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor));
	const int32 LightningSpellCount = TargetASC->GetSpellCountByDamageTypeTag(FAuraGameplayTags::Get().Damage_Lightning);

	const UCurveTable* Coefficients = UAuraAbilitySystemFunctionLibrary::GetCharacterRoleInfo(TargetActor)->ResistanceCalculationCoefficients;
	const float ArmorCoef = Coefficients->FindCurve(FName("Armor"), FString())->Eval(Level);
	const float IntelligenceCoef = Coefficients->FindCurve(FName("Intelligence"), FString())->Eval(Level);
	const float SpellCoef = Coefficients->FindCurve(FName("SpellCount"), FString())->Eval(Level);

	const float LightningResistance = Armor * ArmorCoef + Intelligence * IntelligenceCoef + LightningSpellCount * SpellCoef;
	return LightningResistance;
}
