// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

/**
 * Singleton structure that contains all native GameplayTags used throughout the game
 */

struct FAuraGameplayTags
{
public:
	/**
	 * Gets a reference to the singleton
	 * @return A reference to the structure
	 */
	static const FAuraGameplayTags& Get();

	/**
	 * Registers all tags declared to the project's GameplayTagsManager
	 */
	static void InitializeNativeGameplayTags();

	// Primary attributes
	FGameplayTag Attributes_Primary_Strength;
	FGameplayTag Attributes_Primary_Intelligence;
	FGameplayTag Attributes_Primary_Resilience;
	FGameplayTag Attributes_Primary_Vigor;

	// Secondary attributes
	FGameplayTag Attributes_Secondary_Armor;
	FGameplayTag Attributes_Secondary_ArmorPenetration;
	FGameplayTag Attributes_Secondary_BlockChance;
	FGameplayTag Attributes_Secondary_CriticalHitChance;
	FGameplayTag Attributes_Secondary_CriticalHitDamage;
	FGameplayTag Attributes_Secondary_CriticalHitResistance;
	FGameplayTag Attributes_Secondary_HealthRegeneration;
	FGameplayTag Attributes_Secondary_ManaRegeneration;
	FGameplayTag Attributes_Secondary_MaxHealth;
	FGameplayTag Attributes_Secondary_MaxMana;

	// Damage resistances
	FGameplayTag Attributes_Resistance_Fire;
	FGameplayTag Attributes_Resistance_Lightning;
	FGameplayTag Attributes_Resistance_Arcane;
	FGameplayTag Attributes_Resistance_Physical;

	// Meta attributes (these exist on the attribute set only to perform gameplay mechanic actions)
	FGameplayTag Attributes_Meta_IncomingXP;

	// Player specific attributes
	FGameplayTag Attributes_PlayerStats_AttributePoints;	
	FGameplayTag Attributes_PlayerStats_SpellPoints;

	// Inputs
	FGameplayTag Input_LMB;
	FGameplayTag Input_RMB;
	FGameplayTag Input_1;
	FGameplayTag Input_2;
	FGameplayTag Input_3;
	FGameplayTag Input_4;
	FGameplayTag Input_Passive_1;
	FGameplayTag Input_Passive_2;	

	// Damage types
	FGameplayTag Damage;
	FGameplayTag Damage_Fire;
	FGameplayTag Damage_Lightning;
	FGameplayTag Damage_Arcane;
	FGameplayTag Damage_Physical;
	FGameplayTag Damage_CriticalFactor;

	// Debuff types
	FGameplayTag Debuff_Burn;
	FGameplayTag Debuff_Stun;
	FGameplayTag Debuff_Arcane;
	FGameplayTag Debuff_Physical;

	// Debuff properties (for Gameplay Effect application)
	FGameplayTag Debuff_Chance;
	FGameplayTag Debuff_Damage;
	FGameplayTag Debuff_Duration;
	FGameplayTag Debuff_Frequency;

	// Knockback properties
	FGameplayTag Knockback_Chance;
	FGameplayTag Knockback_Magnitude;

	// Creates the relationship between damage types and their resistances
	TMap<FGameplayTag, FGameplayTag> DamageTypesToResistances;

	// Creates the relationship between damage types and their respective debuff types
	TMap<FGameplayTag, FGameplayTag> DamageTypesToDebuffs;
	
	FGameplayTag Effects_HitReact;

	// Ability status
	FGameplayTag Abilities_HitReact;	
	FGameplayTag Abilities_Status_Locked;
	FGameplayTag Abilities_Status_Eligible;
	FGameplayTag Abilities_Status_Unlocked;
	FGameplayTag Abilities_Status_Equipped;

	// Ability type (regarding activation logic)
	FGameplayTag Abilities_Type_None;
	FGameplayTag Abilities_Type_Offensive;
	FGameplayTag Abilities_Type_Passive;
	FGameplayTag Abilities_Type_GameplayMechanic;

	// Offensive Abilities
	FGameplayTag Abilities_Attack;
	FGameplayTag Abilities_Summon;
	FGameplayTag Abilities_Fire_Firebolt;
	FGameplayTag Abilities_Fire_Fireblast;
	FGameplayTag Abilities_Lightning_Electrocute;
	FGameplayTag Abilities_Arcane_ArcaneShards;

	// Passive abilities
	FGameplayTag Abilities_Passive_HaloOfProtection;
	FGameplayTag Abilities_Passive_LifeSiphon;
	FGameplayTag Abilities_Passive_ManaSiphon;

	FGameplayTag Cooldown_Fire_Firebolt;

	// Combat sockets
	FGameplayTag CombatSocket_Weapon;
	FGameplayTag CombatSocket_Hand_Left;
	FGameplayTag CombatSocket_Hand_Right;
	FGameplayTag CombatSocket_Tail;

	// Attack montages
	FGameplayTag Montage_Attack_1;
	FGameplayTag Montage_Attack_2;
	FGameplayTag Montage_Attack_3;
	FGameplayTag Montage_Attack_4;

	// Used to block player input capabilities
	FGameplayTag Player_Block_InputPressed;
	FGameplayTag Player_Block_InputHeld;
	FGameplayTag Player_Block_InputReleased;
	FGameplayTag Player_Block_CursorTrace;

	// GameplayCues
	FGameplayTag GameplayCues_Fireblast;
	FGameplayTag GameplayCues_ElectricPulse;

private:
	/* The singleton */
	static FAuraGameplayTags GameplayTags;

	/* Whether the initial configuration has been executed */
	bool bInitialized = false;
};