// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "ScalableFloat.h"
#include "Engine/DataAsset.h"
#include "CharacterRoleInfo.generated.h"

class UGameplayEffect;
class UGameplayAbility;
class UCurveTable;

/**
 * A character's RPG role they play in the game
 */
UENUM(BlueprintType)
enum class ECharacterRole : uint8
{
	Elementalist,
	Warrior,
	Ranger
};

/**
 * Data used to configure enemies that belong to a given role
 */
USTRUCT(BlueprintType)
struct FCharacterRoleDefaultInfo
{
	GENERATED_BODY()

	/** GameplayEffect to be applied that sets enemies' primary attributes when the game starts */
	UPROPERTY(EditDefaultsOnly, Category = "Role Defaults")
	TSubclassOf<UGameplayEffect> PrimaryAttributesInitializer;

	/** Abilities to be given to enemies when the game starts */
	UPROPERTY(EditDefaultsOnly, Category = "Role Defaults")
	TArray<TSubclassOf<UGameplayAbility>> RoleStartupAbilities;

	/** Lists the amount of XP awarded to the player when an enemy of this class is killed. Scales by the enemy's level */
	UPROPERTY(EditDefaultsOnly, Category = "Role Defaults")
	FScalableFloat XPReward = FScalableFloat();
};

/**
 * DataAsset containing information used as a reference when initializing enemies 
 */
UCLASS()
class AURA_API UCharacterRoleInfo : public UDataAsset
{
	GENERATED_BODY()

public:
	/**
	 * Gets the info struct of a given role
	 * @param CharacterRole The role to be checked
	 * @return The data about that role's features
	 */
	FCharacterRoleDefaultInfo GetRoleDefaultInfo(ECharacterRole CharacterRole);

	/** Contains all data of role features */
	UPROPERTY(EditDefaultsOnly, Category = "Character Role Defaults")
	TMap<ECharacterRole, FCharacterRoleDefaultInfo> CharacterRoleInformation;

	/** GameplayEffect to be applied to set secondary attributes for all roles */
	UPROPERTY(EditDefaultsOnly, Category = "Common Role Defaults")
	TSubclassOf<UGameplayEffect> SecondaryAttributesInitializer;

	// TODO: check the need of this effect
	UPROPERTY(EditDefaultsOnly, Category = "Common Role Defaults")
	TSubclassOf<UGameplayEffect> SecondaryAttributesInitializer_Infinite;

	/** GameplayEffect to be applied to set vital attributes for all roles */
	UPROPERTY(EditDefaultsOnly, Category = "Common Role Defaults")
	TSubclassOf<UGameplayEffect> VitalAttributesInitializer;

	/** GameplayEffect to be applied to set the player's primary attributes when loading saved game data */
	UPROPERTY(EditDefaultsOnly, Category = "Saved Data")
	TSubclassOf<UGameplayEffect> PrimaryAttributesSetByCaller;

	/** Abilities to be given to all characters of all roles when starting the game */
	UPROPERTY(EditDefaultsOnly, Category = "Common Role Defaults")
	TArray<TSubclassOf<UGameplayAbility>> CommonAbilities;

	/** Lists the coefficients for some secondary attributes applied during damage calculation */
	UPROPERTY(EditDefaultsOnly, Category = "Common Role Defaults|Damage")
	TObjectPtr<UCurveTable> DamageCalculationCoefficients;

	/** Lists the resistance coefficients applied during damage calculation */
	UPROPERTY(EditDefaultsOnly, Category = "Common Role Defaults|Resistance")
	TObjectPtr<UCurveTable> ResistanceCalculationCoefficients;

	/** Configures summon minions ability, accordingly to the enemy's level */
	UPROPERTY(EditDefaultsOnly, Category = "Abilities|Summon Minions")
	TObjectPtr<UCurveTable> SummonMinionsAbilitySettings;
};
