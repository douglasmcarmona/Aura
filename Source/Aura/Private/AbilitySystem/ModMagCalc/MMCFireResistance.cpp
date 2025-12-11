// Gameplay Ability System Course - Aura

#include "AbilitySystem/ModMagCalc/MMCFireResistance.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/HelperMacros.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"
#include "AuraGameplayTags.h"

UMMCFireResistance::UMMCFireResistance()
{
	ArmorDef.AttributeToCapture = UAuraAttributeSet::GetArmorAttribute();
	ArmorDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Source;
	ArmorDef.bSnapshot = false;

	IntelligenceDef.AttributeToCapture = UAuraAttributeSet::GetIntelligenceAttribute();
	IntelligenceDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Source;
	IntelligenceDef.bSnapshot = false;

	RelevantAttributesToCapture.Add(ArmorDef);
	RelevantAttributesToCapture.Add(IntelligenceDef);
}

float UMMCFireResistance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{	
	CREATE_EVALUATION_PARAMETERS(Spec);

	float Armor = 0.f;
	GetCapturedAttributeMagnitude(ArmorDef, Spec, EvaluationParams, Armor);
	Armor = FMath::Max<float>(0.f, Armor);

	float Intelligence = 0.f;
	GetCapturedAttributeMagnitude(IntelligenceDef, Spec, EvaluationParams, Intelligence);
	Intelligence = FMath::Max<float>(0.f, Intelligence);	

	const AActor* SourceActor = Cast<AActor>(Spec.GetContext().GetSourceObject());
	const int32 Level = ICombatInterface::Execute_GetCharacterLevel(SourceActor);

	UAuraAbilitySystemComponent* SourceASC = Cast<UAuraAbilitySystemComponent>(Spec.GetContext().GetInstigatorAbilitySystemComponent());
	const int32 FireSpellCount = SourceASC->GetSpellCountByDamageTypeTag(FAuraGameplayTags::Get().Damage_Fire);

	const UCurveTable* Coefficients = UAuraAbilitySystemFunctionLibrary::GetCharacterRoleInfo(SourceActor)->ResistanceCalculationCoefficients;
	const float ArmorCoef = Coefficients->FindCurve(FName("Armor"), FString())->Eval(Level);
	const float IntelligenceCoef = Coefficients->FindCurve(FName("Intelligence"), FString())->Eval(Level);
	const float SpellCoef = Coefficients->FindCurve(FName("SpellCount"), FString())->Eval(Level);

	const float FireResistance = Armor * ArmorCoef + Intelligence * IntelligenceCoef + FireSpellCount * SpellCoef;
	return FireResistance;
}
