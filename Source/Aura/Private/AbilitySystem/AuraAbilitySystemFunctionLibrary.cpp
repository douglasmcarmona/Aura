// Gameplay Ability System Course - Aura

#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "UI/HUD/AuraHUD.h"
#include "UI/WidgetController/AuraWidgetController.h"
#include "Kismet/GameplayStatics.h"
#include "Player/AuraPlayerState.h"
#include "Game/AuraGameModeBase.h"
#include "AbilitySystemComponent.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemTypes.h"
#include "GameplayEffect.h"
#include "Engine/OverlapResult.h"
#include "Game/AuraGameStateBase.h"
#include "Game/LoadScreenSaveGame.h"

#define DEFINE_WIDGETCONTROLLER_GETTER(Widget) \
    U##Widget##WidgetController* UAuraAbilitySystemFunctionLibrary::Get##Widget##WidgetController(const UObject* WorldContextObject) \
    { \
        FWidgetControllerParams WCParams; \
        AAuraHUD* AuraHUD = nullptr; \
        MakeWidgetControllerParams(WorldContextObject, WCParams, AuraHUD); \
        return AuraHUD->Get##Widget##WidgetController(WCParams); \
    }

#define DEFINE_GAS_DATAINFO_GETTER(DataSource) \
    U##DataSource* UAuraAbilitySystemFunctionLibrary::Get##DataSource(const UObject* WorldContextObject) \
    { \
        const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject)); \
        if (!AuraGameMode) return nullptr; \
        return AuraGameMode->DataSource; \
    }

#define DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_BOOL(EffectContextProperty) \
    bool UAuraAbilitySystemFunctionLibrary::EffectContextProperty(const FGameplayEffectContextHandle& EffectContextHandle) \
    { \
        if (const FAuraGameplayEffectContext* AuraContext = static_cast<const FAuraGameplayEffectContext*>(EffectContextHandle.Get())) \
        { \
            return AuraContext->EffectContextProperty(); \
        } \
    return false;\
    }

#define DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_FLOAT(EffectContextProperty) \
    float UAuraAbilitySystemFunctionLibrary::Get##EffectContextProperty(const FGameplayEffectContextHandle& EffectContextHandle) \
    { \
        if (const FAuraGameplayEffectContext* AuraContext = static_cast<const FAuraGameplayEffectContext*>(EffectContextHandle.Get())) \
        { \
            return AuraContext->Get##EffectContextProperty(); \
        } \
    return 0.f;\
}

#define DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_VECTOR(EffectContextProperty) \
    FVector UAuraAbilitySystemFunctionLibrary::Get##EffectContextProperty(const FGameplayEffectContextHandle& EffectContextHandle) \
    { \
        if (const FAuraGameplayEffectContext* AuraContext = static_cast<const FAuraGameplayEffectContext*>(EffectContextHandle.Get())) \
        { \
            return AuraContext->Get##EffectContextProperty(); \
        } \
        return FVector::ZeroVector;\
    }

#define DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_BOOL(EffectContextProperty) \
    void UAuraAbilitySystemFunctionLibrary::Set##EffectContextProperty(FGameplayEffectContextHandle& EffectContextHandle, bool bIn##EffectContextProperty) \
    { \
        if (FAuraGameplayEffectContext* AuraContext = static_cast<FAuraGameplayEffectContext*>(EffectContextHandle.Get())) \
        { \
            AuraContext->Set##EffectContextProperty(bIn##EffectContextProperty);\
        }\
    }

#define DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_FLOAT(EffectContextProperty) \
    void UAuraAbilitySystemFunctionLibrary::Set##EffectContextProperty(FGameplayEffectContextHandle& EffectContextHandle, float In##EffectContextProperty) \
    { \
        if (FAuraGameplayEffectContext* AuraContext = static_cast<FAuraGameplayEffectContext*>(EffectContextHandle.Get())) \
        { \
            AuraContext->Set##EffectContextProperty(In##EffectContextProperty);\
        }\
    }

#define DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_VECTOR(EffectContextProperty) \
    void UAuraAbilitySystemFunctionLibrary::Set##EffectContextProperty(FGameplayEffectContextHandle& EffectContextHandle, const FVector& In##EffectContextProperty) \
    { \
        if (FAuraGameplayEffectContext* AuraContext = static_cast<FAuraGameplayEffectContext*>(EffectContextHandle.Get())) \
        { \
            AuraContext->Set##EffectContextProperty(In##EffectContextProperty);\
        }\
    }


DEFINE_WIDGETCONTROLLER_GETTER(Overlay)
DEFINE_WIDGETCONTROLLER_GETTER(AttributeMenu)
DEFINE_WIDGETCONTROLLER_GETTER(SpellMenu)

bool UAuraAbilitySystemFunctionLibrary::MakeWidgetControllerParams(const UObject* WorldContextObject, FWidgetControllerParams& OutWCParams, AAuraHUD*& OutAuraHUD)
{    
    APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0);    
    AAuraPlayerState* PS = PC->GetPlayerState<AAuraPlayerState>();

    if (PC && PS && (OutAuraHUD = Cast<AAuraHUD>(PC->GetHUD())) != nullptr)
    {        
        OutWCParams.PlayerController = PC;
        OutWCParams.PlayerState = PS;
        OutWCParams.AbilitySystemComponent = PS->GetAbilitySystemComponent();
        OutWCParams.AttributeSet = PS->GetAttributeSet();
        return true;
    }

    return false;    
}

void UAuraAbilitySystemFunctionLibrary::InitializeDefaultAttributes(const UObject* WorldContextObject, const ECharacterRole CharacterRole, const float Level, UAbilitySystemComponent* AbilitySystemComponent)
{
    AActor* AvatarActor = AbilitySystemComponent->GetAvatarActor();
    UCharacterRoleInfo* ClassInfo = GetCharacterRoleInfo(WorldContextObject);

    FGameplayEffectContextHandle PrimaryAttributesContextHandle = AbilitySystemComponent->MakeEffectContext();
    PrimaryAttributesContextHandle.AddSourceObject(AvatarActor);
    const FGameplayEffectSpecHandle PrimaryAttributesSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(ClassInfo->GetRoleDefaultInfo(CharacterRole).PrimaryAttributesInitializer, Level, PrimaryAttributesContextHandle);
    AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*PrimaryAttributesSpecHandle.Data.Get());

    FGameplayEffectContextHandle SecondaryAttributesContextHandle = AbilitySystemComponent->MakeEffectContext();
    SecondaryAttributesContextHandle.AddSourceObject(AvatarActor);
    const FGameplayEffectSpecHandle SecondaryAttributesSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(ClassInfo->SecondaryAttributesInitializer, Level, SecondaryAttributesContextHandle);
    AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SecondaryAttributesSpecHandle.Data.Get());

    FGameplayEffectContextHandle VitalAttributesContextHandle = AbilitySystemComponent->MakeEffectContext();
    VitalAttributesContextHandle.AddSourceObject(AvatarActor);
    const FGameplayEffectSpecHandle VitalAttributesSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(ClassInfo->VitalAttributesInitializer, Level, VitalAttributesContextHandle);
    AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*VitalAttributesSpecHandle.Data.Get());
}

void UAuraAbilitySystemFunctionLibrary::InitializeDefaultAttributesFromSaveData(const UObject* WorldContextObject,
    UAbilitySystemComponent* AbilitySystemComponent, const ULoadScreenSaveGame* SaveData)
{
    const UCharacterRoleInfo* CharacterClassInfo = GetCharacterRoleInfo(AbilitySystemComponent);
    if (!CharacterClassInfo) return;

    const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();
    const AActor* SourceAvatarActor = AbilitySystemComponent->GetAvatarActor();

    FGameplayEffectContextHandle ContextHandle = AbilitySystemComponent->MakeEffectContext();
    ContextHandle.AddSourceObject(SourceAvatarActor);
    const FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(CharacterClassInfo->PrimaryAttributesSetByCaller, 1.f, ContextHandle);

    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Attributes_Primary_Strength, SaveData->Strength);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Attributes_Primary_Intelligence, SaveData->Intelligence);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Attributes_Primary_Resilience, SaveData->Resilience);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Attributes_Primary_Vigor, SaveData->Vigor);

    AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);

    FGameplayEffectContextHandle SecondaryAttributesContextHandle = AbilitySystemComponent->MakeEffectContext();
    SecondaryAttributesContextHandle.AddSourceObject(SourceAvatarActor);
    const FGameplayEffectSpecHandle SecondaryAttributesSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(CharacterClassInfo->SecondaryAttributesInitializer_Infinite, 1.f, SecondaryAttributesContextHandle);
    AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SecondaryAttributesSpecHandle.Data.Get());

    FGameplayEffectContextHandle VitalAttributesContextHandle = AbilitySystemComponent->MakeEffectContext();
    VitalAttributesContextHandle.AddSourceObject(SourceAvatarActor);
    const FGameplayEffectSpecHandle VitalAttributesSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(CharacterClassInfo->VitalAttributesInitializer, 1.f, VitalAttributesContextHandle);
    AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*VitalAttributesSpecHandle.Data.Get());
    
}

void UAuraAbilitySystemFunctionLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* AbilitySystemComponent, ECharacterRole CharacterRole)
{
    UCharacterRoleInfo* ClassInfo = GetCharacterRoleInfo(WorldContextObject);
    if (!ClassInfo) return;

    for (TSubclassOf<UGameplayAbility> Ability : ClassInfo->CommonAbilities)
    {
        FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability);
        AbilitySystemComponent->GiveAbility(AbilitySpec);
    }

    const FCharacterRoleDefaultInfo& ClassDefaultInfo = ClassInfo->GetRoleDefaultInfo(CharacterRole);
    for (TSubclassOf<UGameplayAbility> Ability : ClassDefaultInfo.RoleStartupAbilities)
    {
        if (AbilitySystemComponent->GetAvatarActor()->Implements<UCombatInterface>())
        {
            const FGameplayAbilitySpec& Spec = FGameplayAbilitySpec(Ability, ICombatInterface::Execute_GetCharacterLevel(AbilitySystemComponent->GetAvatarActor()));
            AbilitySystemComponent->GiveAbility(Spec);
        }
    }
}

DEFINE_GAS_DATAINFO_GETTER(CharacterRoleInfo)
DEFINE_GAS_DATAINFO_GETTER(AbilityInfo)
DEFINE_GAS_DATAINFO_GETTER(LootTiers)

DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_BOOL(IsBlockedHit)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_BOOL(IsCriticalHit)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_BOOL(IsSuccessfulDebuff)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_BOOL(IsRadialDamage)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_FLOAT(DebuffDamage)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_FLOAT(DebuffDuration)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_FLOAT(DebuffFrequency)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_FLOAT(RadialDamageInnerRadius)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_FLOAT(RadialDamageOuterRadius)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_VECTOR(DeathImpulse)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_VECTOR(Knockback)
DEFINE_DAMAGE_EFFECT_CONTEXT_GETTER_VECTOR(RadialDamageOrigin)

DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_BOOL(IsBlockedHit)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_BOOL(IsCriticalHit)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_BOOL(IsSuccessfulDebuff)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_BOOL(IsRadialDamage)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_FLOAT(DebuffDamage)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_FLOAT(DebuffDuration)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_FLOAT(DebuffFrequency)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_FLOAT(RadialDamageInnerRadius)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_FLOAT(RadialDamageOuterRadius)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_VECTOR(DeathImpulse)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_VECTOR(Knockback)
DEFINE_DAMAGE_EFFECT_CONTEXT_SETTER_VECTOR(RadialDamageOrigin)

FGameplayTag UAuraAbilitySystemFunctionLibrary::GetDebuffDamageType(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FAuraGameplayEffectContext* AuraContext = static_cast<const FAuraGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return AuraContext->GetDamageType().IsValid() ? *AuraContext->GetDamageType() : FGameplayTag();
    }
    return FGameplayTag();
}

void UAuraAbilitySystemFunctionLibrary::SetDebuffDamageType(FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InDamageType)
{
    if (FAuraGameplayEffectContext* AuraContext = static_cast<FAuraGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        AuraContext->SetDamageType(InDamageType);
    }
}

TArray<FGameplayTag> UAuraAbilitySystemFunctionLibrary::GetGameplayEffectModifierDataTagsSetByCaller(
    const TSubclassOf<UGameplayEffect>& GameplayEffectClass)
{
    TArray<FGameplayTag> Tags;
    UGameplayEffect* GameplayEffect = GameplayEffectClass.GetDefaultObject();
    check(GameplayEffect);
      
    for (FGameplayModifierInfo& ModInfo : GameplayEffect->Modifiers)
    {
        if (ModInfo.ModifierMagnitude.GetMagnitudeCalculationType() == EGameplayEffectMagnitudeCalculation::SetByCaller)
        {
            Tags.AddUnique(ModInfo.ModifierMagnitude.GetSetByCallerFloat().DataTag);
        }
    }
    
    return Tags;
}

EHitCondition UAuraAbilitySystemFunctionLibrary::GetHitCondition(const bool bIsBlockedHit, const bool bIsCriticalHit)
{
    int32 Condition = 0;
    Condition = bIsBlockedHit ? ++Condition : Condition;
    Condition = bIsCriticalHit ? Condition + 2 : Condition;
    return static_cast<EHitCondition>(Condition);
}

bool UAuraAbilitySystemFunctionLibrary::AreNotFriends(const AActor* FirstActor, const AActor* SecondActor)
{
    const bool bFirstIsPlayer = FirstActor->ActorHasTag("Player");
    const bool bFirstIsEnemy = FirstActor->ActorHasTag("Enemy");
    bool bFirstIsValid = true;

    const bool bSecondIsPlayer = SecondActor->ActorHasTag("Player");
    const bool bSecondIsEnemy = SecondActor->ActorHasTag("Enemy");
    bool bSecondIsValid = true;

    if (bFirstIsPlayer) bFirstIsValid = !bFirstIsEnemy;    
    else if (bFirstIsEnemy) bFirstIsValid = !bFirstIsPlayer;
    
    if (bSecondIsPlayer) bSecondIsValid = !bSecondIsEnemy;    
    else if (bSecondIsEnemy) bSecondIsValid = !bSecondIsPlayer;    

    checkf(bFirstIsValid && bSecondIsValid, TEXT("[%s] cannot be a player and a enemy at the same time"), !bFirstIsValid ? *FirstActor->GetName() : *SecondActor->GetName());

    const bool bBothArePlayers = bFirstIsPlayer && bSecondIsPlayer;
    const bool bBothAreEnemies = bFirstIsEnemy && bSecondIsEnemy;
    
    return !bBothArePlayers && !bBothAreEnemies;
}

void UAuraAbilitySystemFunctionLibrary::ApplyDamageEffect(const FDamageEffectParams& DamageParams)
{
    if (DamageParams.TargetAbilitySystemComponent)
    {
        const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();
        FGameplayEffectContextHandle Context = DamageParams.SourceAbilitySystemComponent->MakeEffectContext();
        Context.AddSourceObject(DamageParams.SourceAbilitySystemComponent->GetAvatarActor());
        SetDeathImpulse(Context, DamageParams.DeathImpulse);
        SetKnockback(Context, DamageParams.Knockback);
        SetIsRadialDamage(Context, DamageParams.bIsRadialDamage);
        SetRadialDamageInnerRadius(Context, DamageParams.RadialDamageInnerRadius);
        SetRadialDamageOuterRadius(Context, DamageParams.RadialDamageOuterRadius);
        SetRadialDamageOrigin(Context, DamageParams.RadialDamageOrigin);
        
        const FGameplayEffectSpecHandle DamageSpecHandle = DamageParams.SourceAbilitySystemComponent->MakeOutgoingSpec(DamageParams.DamageGameplayEffectClass, 1.f, Context);
        UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle, DamageParams.DamageType, DamageParams.BaseDamage);
        UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle, GameplayTags.Debuff_Chance, DamageParams.DebuffChance);
        UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle, GameplayTags.Debuff_Damage, DamageParams.DebuffDamage);
        UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle, GameplayTags.Debuff_Duration, DamageParams.DebuffDuration);
        UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle, GameplayTags.Debuff_Frequency, DamageParams.DebuffFrequency);
        UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle, GameplayTags.Damage_CriticalFactor, DamageParams.CriticalDamageFactor);
        DamageParams.SourceAbilitySystemComponent->ApplyGameplayEffectSpecToTarget(*DamageSpecHandle.Data.Get(), DamageParams.TargetAbilitySystemComponent);
    }
}

void UAuraAbilitySystemFunctionLibrary::GetAllLivePlayersWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors, const TArray<AActor*> ActorsToIgnore, float Radius, const FVector& SphereOrigin, bool bDebug)
{
    FCollisionQueryParams SphereParams;
    SphereParams.AddIgnoredActors(ActorsToIgnore);

    TArray<FOverlapResult> Overlaps;
    if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
    {
        World->OverlapMultiByObjectType(Overlaps, SphereOrigin, FQuat::Identity, FCollisionObjectQueryParams(FCollisionObjectQueryParams::InitType::AllDynamicObjects), FCollisionShape::MakeSphere(Radius), SphereParams);
        for (FOverlapResult Overlap : Overlaps)
        {
            AActor* OverlappingActor = Overlap.GetActor();
            if (OverlappingActor->Implements<UCombatInterface>() && !ICombatInterface::Execute_IsDead(OverlappingActor))
            {
                OutOverlappingActors.AddUnique(OverlappingActor);
                if (bDebug)
                {
                    UKismetSystemLibrary::DrawDebugSphere(
                        WorldContextObject,
                        SphereOrigin,
                        Radius,
                        12,
                        FLinearColor::Red,
                        3.f
                    );
                }
            }
        }
    }
}

void UAuraAbilitySystemFunctionLibrary::GetClosestTargets(const int32 MaxNumTargets, const FVector& Origin,
    const TArray<AActor*>& Actors, TArray<AActor*>& OutClosestTargets, float MaxDistance)
{    
    if (Actors.IsEmpty())
    {
        OutClosestTargets.Empty();
        return;
    }    
    
    OutClosestTargets = Actors;    
    if (OutClosestTargets.Num() <= MaxNumTargets) return;

    Algo::Sort(OutClosestTargets, [&Origin](const AActor* A, const AActor* B)
    {
        const double DistanceA = FVector::DistSquared(A->GetActorLocation(), Origin);
        const double DistanceB = FVector::DistSquared(B->GetActorLocation(), Origin);
        return DistanceA < DistanceB;
    });
    
    OutClosestTargets.RemoveAt(MaxNumTargets, OutClosestTargets.Num() - MaxNumTargets);
    OutClosestTargets.RemoveAll([MaxDistance, Origin](const AActor* Target)
    {
        return FVector::Dist(Target->GetActorLocation(), Origin) > MaxDistance;
    });
}

int32 UAuraAbilitySystemFunctionLibrary::GetXPRewardByClassAndLevel(const UObject* WorldContextObject,
                                                                    ECharacterRole CharacterRole, int32 CharacterLevel)
{
    UCharacterRoleInfo* ClassInfo = GetCharacterRoleInfo(WorldContextObject);
    if (!ClassInfo) return 0;

    const FCharacterRoleDefaultInfo& Info = ClassInfo->GetRoleDefaultInfo(CharacterRole);
    float XPReward = Info.XPReward.GetValueAtLevel(CharacterLevel);

    return static_cast<int32>(XPReward);
}

TArray<FRotator> UAuraAbilitySystemFunctionLibrary::GetEvenlySpacedRotators(const FVector& Forward, const FVector& RotationAxis, const int32 NumRotators, const float SpreadAngle)
{
    TArray<FRotator> Rotators;
    if (NumRotators < 1) return Rotators;

    const FVector SpreadLeftEdge = Forward.RotateAngleAxis(-SpreadAngle / 2.f, RotationAxis);

    if (NumRotators > 1)
    {
        const float DeltaSpread = SpreadAngle / (NumRotators);
        for (int32 i = 0; i < NumRotators; i++)
        {
            const FRotator Rotation = SpreadLeftEdge.RotateAngleAxis(DeltaSpread * i, RotationAxis).Rotation();
            Rotators.Add(Rotation);
        }
    }
    else
    {
        Rotators.Add(Forward.Rotation());
    }
    
    return Rotators;
}

TArray<FVector> UAuraAbilitySystemFunctionLibrary::GetEvenlyRotatedVectors(const FVector& Forward, const FVector& RotationAxis, const int32 NumRotators, const float SpreadAngle)
{
    TArray<FVector> Vectors;
    if (NumRotators < 1) return Vectors;

    const FVector SpreadLeftEdge = Forward.RotateAngleAxis(-SpreadAngle / 2.f, RotationAxis);

    if (NumRotators > 1)
    {
        const float DeltaSpread = SpreadAngle / (NumRotators - 1);
        for (int32 i = 0; i < NumRotators; i++)
        {
            const FVector Direction = SpreadLeftEdge.RotateAngleAxis(DeltaSpread * i, RotationAxis);
            Vectors.Add(Direction);
        }
    }
    else
    {
        Vectors.Add(Forward);
    }
    
    return Vectors;
}
