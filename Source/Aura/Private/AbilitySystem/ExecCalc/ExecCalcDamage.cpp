// Gameplay Ability System Course - Aura


#include "AbilitySystem/ExecCalc/ExecCalcDamage.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/HelperMacros.h"
#include "AbilitySystem/Data/CharacterRoleInfo.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/GameplayStatics.h"

struct AuraDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(Armor);
	DECLARE_ATTRIBUTE_CAPTUREDEF(BlockChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(ArmorPenetration);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitDamage);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitResistance);

	DECLARE_ATTRIBUTE_CAPTUREDEF(ArcaneResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(FireResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(LightningResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(PhysicalResistance);

	TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition> TagsToCaptureDefs;

	AuraDamageStatics()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, Armor, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, BlockChance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, ArmorPenetration, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitChance, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitDamage, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitResistance, Target, false);

		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, ArcaneResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, FireResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, LightningResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, PhysicalResistance, Target, false);

		const FAuraGameplayTags& Tags = FAuraGameplayTags::Get();

		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_Armor, ArmorDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_BlockChance, BlockChanceDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_ArmorPenetration, ArmorPenetrationDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitChance, CriticalHitChanceDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitDamage, CriticalHitDamageDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitResistance, CriticalHitResistanceDef);

		TagsToCaptureDefs.Add(Tags.Attributes_Resistance_Arcane, ArcaneResistanceDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Resistance_Fire, FireResistanceDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Resistance_Lightning, LightningResistanceDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Resistance_Physical, PhysicalResistanceDef);
	}
};

static const AuraDamageStatics& DamageStatics()
{
	static AuraDamageStatics DStatics;
	return DStatics;
}

UExecCalcDamage::UExecCalcDamage()
{
	RelevantAttributesToCapture.Add(DamageStatics().ArmorDef);
	RelevantAttributesToCapture.Add(DamageStatics().BlockChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().ArmorPenetrationDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitDamageDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitResistanceDef);

	RelevantAttributesToCapture.Add(DamageStatics().ArcaneResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().FireResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().LightningResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().PhysicalResistanceDef);
}

void UExecCalcDamage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	auto& Statics = DamageStatics();
	const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();
	
	AActor* SourceAvatar = ExecutionParams.GetSourceAbilitySystemComponent()->GetAvatarActor();
	AActor* TargetAvatar = ExecutionParams.GetTargetAbilitySystemComponent()->GetAvatarActor();

	int32 SourceLevel = SourceAvatar->Implements<UCombatInterface>() ? ICombatInterface::Execute_GetCharacterLevel(SourceAvatar) : 1;
	int32 TargetLevel = TargetAvatar->Implements<UCombatInterface>() ? ICombatInterface::Execute_GetCharacterLevel(TargetAvatar) : 1;

	const FGameplayEffectSpec Spec = ExecutionParams.GetOwningSpec();
	CREATE_EVALUATION_PARAMETERS(Spec);

	HandleDebuff(Spec, ExecutionParams, EvaluationParams);	
	
	CAPTURE_ATTRIBUTE_MAGNITUDE(Armor, Statics.ArmorDef, Target, EvaluationParams, ExecutionParams);
	CAPTURE_ATTRIBUTE_MAGNITUDE(BlockChance, Statics.BlockChanceDef, Target, EvaluationParams, ExecutionParams);
	CAPTURE_ATTRIBUTE_MAGNITUDE(ArmorPenetration, Statics.ArmorPenetrationDef, Source, EvaluationParams, ExecutionParams);
	CAPTURE_ATTRIBUTE_MAGNITUDE(CriticalHitChance, Statics.CriticalHitChanceDef, Source, EvaluationParams, ExecutionParams);
	CAPTURE_ATTRIBUTE_MAGNITUDE(CriticalHitDamage, Statics.CriticalHitDamageDef, Source, EvaluationParams, ExecutionParams);
	CAPTURE_ATTRIBUTE_MAGNITUDE(CriticalHitResistance, Statics.CriticalHitResistanceDef, Target, EvaluationParams, ExecutionParams);

	UCurveTable* Coefficients = UAuraAbilitySystemFunctionLibrary::GetCharacterRoleInfo(SourceAvatar)->DamageCalculationCoefficients.Get();
	FRealCurve* ArmorPenetrationCurve = Coefficients->FindCurve(FName("ArmorPenetration"), FString());
	FRealCurve* EffectiveArmorCurve = Coefficients->FindCurve(FName("EffectiveArmor"), FString());
	FRealCurve* CriticalHitResistanceCurve = Coefficients->FindCurve(FName("CriticalHitResistance"), FString());

	const float EvaluatedArmorPenetrationCoef = ArmorPenetrationCurve->Eval(SourceLevel);
	const float EvaluatedEffectiveArmorCoef = EffectiveArmorCurve->Eval(TargetLevel);
	const float EvaluatedCriticalHitResistanceCoef = CriticalHitResistanceCurve->Eval(TargetLevel);

	const float EffectiveArmor = TargetArmor * (100 - SourceArmorPenetration * EvaluatedArmorPenetrationCoef) / 100.f;
	const float EffectiveCriticalHitChance = SourceCriticalHitChance * (100 - TargetCriticalHitResistance * EvaluatedCriticalHitResistanceCoef) / 100.f;

	const bool bCriticalHit = EffectiveCriticalHitChance >= FMath::RandRange(1.f, 100.f);
	const bool bBlocked = TargetBlockChance >= FMath::RandRange(1.f, 100.f);
	FGameplayEffectContextHandle ContextHandle = Spec.GetContext();
	UAuraAbilitySystemFunctionLibrary::SetIsBlockedHit(ContextHandle, bBlocked);
	UAuraAbilitySystemFunctionLibrary::SetIsCriticalHit(ContextHandle, bCriticalHit);
	
	float Damage = 0.f;
	for (const TPair<FGameplayTag, FGameplayTag>& Pair : FAuraGameplayTags::Get().DamageTypesToResistances)
	{
		FGameplayTag DamageTypeTag = Pair.Key;
		FGameplayTag ResistanceTag = Pair.Value;

		checkf(Statics.TagsToCaptureDefs.Contains(ResistanceTag), TEXT("TagsToCaptureDefs doesn't contain Tag [%s] in ExecCalc_Damage"), *ResistanceTag.ToString());
		const FGameplayEffectAttributeCaptureDefinition CapturedResistanceDef = Statics.TagsToCaptureDefs[ResistanceTag];

		float DamageTypeValue = Spec.GetSetByCallerMagnitude(DamageTypeTag, false);
		if (DamageTypeValue <= 0.f) continue;
		
		float ResistanceValue = 0.f;
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(CapturedResistanceDef, EvaluationParams, ResistanceValue);
		ResistanceValue = FMath::Clamp(ResistanceValue, 0.f, 100.f);
		DamageTypeValue *= (100.f - ResistanceValue) / 100.f;

		if (UAuraAbilitySystemFunctionLibrary::IsRadialDamage(ContextHandle))
		{
			ICombatInterface* TargetCI = Cast<ICombatInterface>(TargetAvatar);
			TargetCI->GetOnDamageReceivedDelegate().AddLambda([&](float DamageAmount)
			{
				DamageTypeValue = DamageAmount;
			});

			UGameplayStatics::ApplyRadialDamageWithFalloff(
				TargetAvatar,
				DamageTypeValue,
				0.f,
				UAuraAbilitySystemFunctionLibrary::GetRadialDamageOrigin(ContextHandle),
				UAuraAbilitySystemFunctionLibrary::GetRadialDamageInnerRadius(ContextHandle),
				UAuraAbilitySystemFunctionLibrary::GetRadialDamageOuterRadius(ContextHandle),
				1.f,
				UDamageType::StaticClass(),
				TArray<AActor*>(),
				SourceAvatar,
				nullptr);
		}
		
		Damage += DamageTypeValue;
	}

	const float CriticalDamageFactor = Spec.GetSetByCallerMagnitude(GameplayTags.Damage_CriticalFactor, false, 1);
	const float EffectiveCriticalDamage = SourceCriticalHitDamage * CriticalDamageFactor;
	Damage = bCriticalHit ? 2 * Damage + EffectiveCriticalDamage : Damage;
	Damage = bBlocked ? Damage / 2 : Damage;
	Damage *= (100 - EffectiveArmor * EvaluatedEffectiveArmorCoef) / 100.f;

	const FGameplayModifierEvaluatedData EvaluatedData(UAuraAttributeSet::GetIncomingDamageAttribute(), EGameplayModOp::Override, Damage);
	OutExecutionOutput.AddOutputModifier(EvaluatedData);
}

void UExecCalcDamage::HandleDebuff(const FGameplayEffectSpec& Spec, const FGameplayEffectCustomExecutionParameters& ExecutionParams, const FAggregatorEvaluateParameters& EvaluationParams)
{
	const AuraDamageStatics& Statics = DamageStatics();
	const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();
	
	for (TTuple<FGameplayTag, FGameplayTag> Pair : GameplayTags.DamageTypesToDebuffs)
	{
		const FGameplayTag& DamageType = Pair.Key;
		const float TypeDamage = Spec.GetSetByCallerMagnitude(DamageType, false, -1.f);
		if (TypeDamage >= 0.f)
		{
			const float SourceDebuffChance = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Chance, false, -1.f);
			const FGameplayTag& ResistanceTag = GameplayTags.DamageTypesToResistances[DamageType];
			CAPTURE_ATTRIBUTE_MAGNITUDE(DebuffResistance, Statics.AuraDamageStatics::TagsToCaptureDefs[ResistanceTag], Target, EvaluationParams, ExecutionParams);
			const float EffectiveDebuffChance = SourceDebuffChance * (100 - (TargetDebuffResistance)/2) / 100.f;
			const bool bDebuff = EffectiveDebuffChance >= FMath::RandRange(1.f, 100.f);

			if (bDebuff)
			{
				FGameplayEffectContextHandle Handle = Spec.GetContext();
				
				const float DebuffDamage = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Damage, false, -1.f);
				const float DebuffDuration = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Duration, false, -1.f);
				const float DebuffFrequency = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Frequency, false, -1.f);
				UAuraAbilitySystemFunctionLibrary::SetIsSuccessfulDebuff(Handle, bDebuff);
				UAuraAbilitySystemFunctionLibrary::SetDebuffDamage(Handle, DebuffDamage);
				UAuraAbilitySystemFunctionLibrary::SetDebuffDuration(Handle, DebuffDuration);
				UAuraAbilitySystemFunctionLibrary::SetDebuffFrequency(Handle, DebuffFrequency);
				UAuraAbilitySystemFunctionLibrary::SetDebuffDamageType(Handle, DamageType);
			}
		}
	}
}
