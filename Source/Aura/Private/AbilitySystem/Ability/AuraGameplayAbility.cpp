// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/AuraGameplayAbility.h"

#include "AbilitySystemGlobals.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/Ability/Utils/SpawnedActorTracker.h"

UAuraGameplayAbility::UAuraGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	static ConstructorHelpers::FObjectFinder<UCurveTable> CurveTableFinder(TEXT("/Game/Blueprints/AbilitySystem/Data/CT_AbilityCost.CT_AbilityCost"));
	if (CurveTableFinder.Succeeded())
	{
		AbilityCostCurveTable = CurveTableFinder.Object;
	}	
}

void UAuraGameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);
	if (bSpawnedActorDestroyedEndsAbility)
	{
		SpawnedActorTracker = NewObject<USpawnedActorTracker>(this);	
	}
}

FString UAuraGameplayAbility::GetHeaderText(const FString& AbilityName, const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) const
{	
	return FString::Printf(TEXT(
		"<Title>%s</>\n\n"
		"<Small>Mana Cost: </><ManaCost>%.1f</>\n"
		"<Small>Cooldown: </><Cooldown>%.1f</><Small> s</>\n\n"),
		*AbilityName.ToUpper(), GetManaCost(Level, AbilitySystemComponent), GetCooldown());
}

FString UAuraGameplayAbility::GetNextLevelHeaderText(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) const
{
	return FString::Printf(TEXT(
		"<Title>NEXT LEVEL</>\n\n"
		"<Small>Mana Cost: </><ManaCost>%.1f</>\n"
		"<Small>Cooldown: </><Cooldown>%.1f</><Small> s</>\n\n"),
		GetManaCost(Level, AbilitySystemComponent), GetCooldown());
}

FString UAuraGameplayAbility::GetLevelText(const int32 Level) const
{
	return FString::Printf(TEXT("\n\n<Small>Level: </><Level>%d</>"), Level);
}

FString UAuraGameplayAbility::GetDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent)
{	
	return FString::Printf(TEXT("<Default>%s, </><Level>%d</d>"), L"Default ability name - Lorem Ipsum Lorem Ipsum Lorem Ipsum Lorem Ipsum Lorem Ipsum Lorem Ipsum Lorem Ipsum Lorem Ipsum", Level);	
}

FString UAuraGameplayAbility::GetNextLevelDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	return FString::Printf(TEXT("<Default>Cause much more damage</>"));
}

FString UAuraGameplayAbility::GetLockedDescription(const int32 Level)
{	
	return FString::Printf(TEXT("<Default>Spell unlocked at level %d</>"), Level);
}

float UAuraGameplayAbility::GetManaCost(float Level, UAbilitySystemComponent* AbilitySystemComponent) const
{
	if (AbilitySystemComponent && AbilityCostCurveTable)
	{		
		const FGameplayTag& AbilityTag = GetAssetTags().First();
		const int32 PlayerLevel = ICombatInterface::Execute_GetCharacterLevel(AbilitySystemComponent->GetAvatarActor());
		if (const FRealCurve* CostCurve = AbilityCostCurveTable->FindCurve(FName(AbilityTag.GetTagName()), FString()))
		{
			const float BaseCost = CostCurve->Eval(PlayerLevel);
			return BaseCost * (.75f + .25f * Level);
		}
	}
	return 0.f;
}

float UAuraGameplayAbility::GetCooldown() const
{
	float Cooldown = 0.0f;
	if (const UGameplayEffect* CooldownEffect = GetCooldownGameplayEffect())
	{
		CooldownEffect->DurationMagnitude.GetStaticMagnitudeIfPossible(1.f, Cooldown);
	}
	return Cooldown;
}

bool UAuraGameplayAbility::IsAbilityActive() const
{
	return (GetCurrentAbilitySpec() && GetCurrentAbilitySpec()->IsActive());	
}

void UAuraGameplayAbility::StartupSpawnedActorTracker()
{
	if (SpawnedActorClass && SpawnedActorTracker)
	{
		SpawnedActorTracker->StartTracking(GetAvatarActorFromActorInfo(), SpawnedActorClass);
		SpawnedActorTracker->OnSpawnedActorDestroyed.AddLambda([this]()
		{
			CommitAbilityCooldown(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false);
			EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);			
		});
	}
}

bool UAuraGameplayAbility::IsTrackingSpawnedActor() const
{
	return SpawnedActorTracker != nullptr && SpawnedActorTracker->IsTracking();
}

AActor* UAuraGameplayAbility::GetTrackedActor() const
{
	if (SpawnedActorTracker)
	{
		return SpawnedActorTracker->TrackedActor.Get();
	}
	return nullptr;
}
