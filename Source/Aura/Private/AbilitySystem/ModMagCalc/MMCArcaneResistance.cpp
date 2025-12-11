// Gameplay Ability System Course - Aura

#include "AbilitySystem/ModMagCalc/MMCArcaneResistance.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/HelperMacros.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"

UMMCArcaneResistance::UMMCArcaneResistance()
{
	ArmorDef.AttributeToCapture = UAuraAttributeSet::GetArmorAttribute();
	ArmorDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	ArmorDef.bSnapshot = false;

	IntelligenceDef.AttributeToCapture = UAuraAttributeSet::GetIntelligenceAttribute();
	IntelligenceDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	IntelligenceDef.bSnapshot = false;
}

float UMMCArcaneResistance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	CREATE_EVALUATION_PARAMETERS(Spec);

	float Armor = 0.f;
	GetCapturedAttributeMagnitude(ArmorDef, Spec, EvaluationParams, Armor);
	Armor = FMath::Max(0.f, Armor);

	float Intelligence = 0.f;
	GetCapturedAttributeMagnitude(IntelligenceDef, Spec, EvaluationParams, Intelligence);
	Intelligence = FMath::Max(0.f, Intelligence);
	int32 Level = ICombatInterface::Execute_GetCharacterLevel(Spec.GetContext().GetSourceObject());
	UE_LOG(LogTemp, Log, TEXT("%s level: %i"), *Spec.GetContext().GetSourceObject()->GetName(), Level);
	
	UAuraAbilitySystemComponent* TargetASC = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Cast<AActor>(Spec.GetContext().GetSourceObject())));
	const int32 ArcaneSpellCount = TargetASC->GetSpellCountByDamageTypeTag(FAuraGameplayTags::Get().Damage_Arcane);

	const UCurveTable* Coefficients = UAuraAbilitySystemFunctionLibrary::GetCharacterRoleInfo(Spec.GetContext().GetSourceObject())->ResistanceCalculationCoefficients;
	const float ArmorCoef = Coefficients->FindCurve(FName("Armor"), FString())->Eval(Level);
	const float IntelligenceCoef = Coefficients->FindCurve(FName("Intelligence"), FString())->Eval(Level);
	const float SpellCoef = Coefficients->FindCurve(FName("SpellCount"), FString())->Eval(Level);

	const float ArcaneResistance = Armor * ArmorCoef + Intelligence * IntelligenceCoef + ArcaneSpellCount * SpellCoef;
	return ArcaneResistance;
}
