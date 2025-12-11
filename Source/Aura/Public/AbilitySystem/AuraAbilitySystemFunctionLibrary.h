// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Interaction/CombatInterface.h"
#include "AuraAbilitySystemFunctionLibrary.generated.h"

class ULoadScreenSaveGame;
struct FDamageEffectParams;
struct FWidgetControllerParams;
class USpellMenuWidgetController;
class UAuraWidgetController;
class UOverlayWidgetController;
class UAttributeMenuWidgetController;
class UAbilityInfo;
class UCharacterRoleInfo;

/**
 * Our blueprint function library - Contains all kinds of helpful functions which support the gameplay mechanics.
 */
UCLASS()
class AURA_API UAuraAbilitySystemFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/*
	 * WidgetController
	 */
	
	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Widget Controller", meta = (DefaultToSelf = "WorldContextObject"))
	static UOverlayWidgetController* GetOverlayWidgetController(const UObject* WorldContextObject);	
	
	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Widget Controller", meta = (DefaultToSelf = "WorldContextObject"))
	static UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const UObject* WorldContextObject);	

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Widget Controller", meta = (DefaultToSelf = "WorldContextObject"))
	static USpellMenuWidgetController* GetSpellMenuWidgetController(const UObject* WorldContextObject);	

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Widget Controller", meta = (DefaultToSelf = "WorldContextObject"))
	static bool MakeWidgetControllerParams(const UObject* WorldContextObject, FWidgetControllerParams& OutWCParams, AAuraHUD*& OutAuraHUD);

	/*
	 * Character Class Defaults
	 */
	
	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Character Class Defaults")
	static void InitializeDefaultAttributes(const UObject* WorldContextObject, const ECharacterRole CharacterRole, const float Level, UAbilitySystemComponent* AbilitySystemComponent);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Character Class Defaults")
	static void InitializeDefaultAttributesFromSaveData(const UObject* WorldContextObject, UAbilitySystemComponent* AbilitySystemComponent, const ULoadScreenSaveGame* SaveData);
	
	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Character Class Defaults")
	static void GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* AbilitySystemComponent, ECharacterRole CharacterRole);

	/*
	 * DataAssets
	 */
	
	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Data Assets")
	static UCharacterRoleInfo* GetCharacterRoleInfo(const UObject* WorldContextObject);	

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Data Assets")
	static UAbilityInfo* GetAbilityInfo(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Data Assets", meta = (DefaultToSelf = "WorldContextObject"))
	static ULootTiers* GetLootTiers(const UObject* WorldContextObject);

	/*
	 * Gameplay Effects Getters
	 */

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static TArray<FGameplayTag> GetGameplayEffectModifierDataTagsSetByCaller(const TSubclassOf<UGameplayEffect>& GameplayEffectClass);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static bool IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle);	

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static bool IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static bool IsSuccessfulDebuff(const FGameplayEffectContextHandle& EffectContextHandle);	

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static float GetDebuffDamage(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static float GetDebuffDuration(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static float GetDebuffFrequency(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static FGameplayTag GetDebuffDamageType(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static FVector GetDeathImpulse(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static FVector GetKnockback(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static bool IsRadialDamage(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static float GetRadialDamageInnerRadius(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static float GetRadialDamageOuterRadius(const FGameplayEffectContextHandle& EffectContextHandle);

	UFUNCTION(BlueprintPure, Category = "Aura Ability System Function Library|Gameplay Effects")
	static FVector GetRadialDamageOrigin(const FGameplayEffectContextHandle& EffectContextHandle);
		
	/*
	 * Gameplay Effects Setters
	 */

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetIsBlockedHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetIsCriticalHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetIsSuccessfulDebuff(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsSuccessfulDebuff);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetDebuffDamage(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InDebuffDamage);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetDebuffDuration(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InDebuffDuration);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetDebuffFrequency(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InDebuffFrequency);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetDebuffDamageType(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InDamageType);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetDeathImpulse(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FVector& InDeathImpulse);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetKnockback(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FVector& InKnockback);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetIsRadialDamage(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsRadialDamage);
	
	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetRadialDamageInnerRadius(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InRadialDamageInnerRadius);

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetRadialDamageOuterRadius(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InRadialDamageOuterRadius);
	
	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void SetRadialDamageOrigin(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FVector& InRadialDamageOrigin);
	
	
	/*
	 * Gameplay Mechanincs
	 */

	UFUNCTION(BlueprintCallable, Category = "Aura Ability System Function Library|Gameplay Effects")
	static void ApplyDamageEffect(const FDamageEffectParams& DamageParams);
	
	UFUNCTION(BlueprintPure, Category = "GameplayMechanics")
	static EHitCondition GetHitCondition(const bool bIsBlockedHit, const bool bIsCriticalHit);

	UFUNCTION(BlueprintPure, Category = "GameplayMechanics")
	static bool AreNotFriends(const AActor* FirstActor, const AActor* SecondActor);

	UFUNCTION(BlueprintPure, Category = "GameplayMechanics")
	static void GetAllLivePlayersWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors, const TArray<AActor*> ActorsToIgnore, float Radius, const FVector& SphereOrigin, bool bDebug = false);

	UFUNCTION(BlueprintPure, Category = "GameplayMechanics")
	static void GetClosestTargets(const int32 MaxNumTargets, const FVector& Origin, const TArray<AActor*>& Actors, TArray<AActor*>& OutClosestTargets, float MaxDistance = 10000.f);

	static int32 GetXPRewardByClassAndLevel(const UObject* WorldContextObject, ECharacterRole CharacterRole, int32 CharacterLevel);

	UFUNCTION(BlueprintPure, Category = "GameplayMechanics")
	static TArray<FRotator> GetEvenlySpacedRotators(const FVector& Forward, const FVector& RotationAxis, const int32 NumRotators, const float SpreadAngle);

	UFUNCTION(BlueprintPure, Category = "GameplayMechanics")
	static TArray<FVector> GetEvenlyRotatedVectors(const FVector& Forward, const FVector& RotationAxis, const int32 NumRotators, const float SpreadAngle);
};
