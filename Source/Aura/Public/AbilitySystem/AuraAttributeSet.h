// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "AuraAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
 	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
 	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
 	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
 	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

class ACharacter;

/**
 * Groups relevant information regarding an application of a GameplayEffect, which, in turn, are used to handle updates
 * on the attributes, depending on the effect
 */
USTRUCT()
struct FEffectProperties
{
	GENERATED_BODY()

	FEffectProperties() {}

	/** The ASC that applied the effect */
	UPROPERTY()
	UAbilitySystemComponent* SourceASC = nullptr;

	/** The avatar actor of the ASC that applied the effect */
	UPROPERTY()
	AActor* SourceAvatarActor = nullptr;

	/** The controller possessing the avatar actor of the ASC that applied the effect */
	UPROPERTY()
	AController* SourceController = nullptr;

	/** The avatar actor of the ASC that applied the effect cast to a character object */
	UPROPERTY()
	ACharacter* SourceCharacter = nullptr;

	/** The ASC the effect was applied on */
	UPROPERTY()
	UAbilitySystemComponent* TargetASC = nullptr;

	/** The avatar actor of the ASC the effect was applied on */
	UPROPERTY()
	AActor* TargetAvatarActor = nullptr;

	/** The controller possessing the avatar actor of the ASC the effect was applied on */
	UPROPERTY()
	AController* TargetController = nullptr;

	/** The avatar actor of the ASC the effect was applied on cast to a character object */
	UPROPERTY()
	ACharacter* TargetCharacter = nullptr;

	/** The context handle related to the effect applied */
	FGameplayEffectContextHandle EffectContextHandle;
};

/**
 * Custom attribute set class. Lists all attributes defined for the characters in the game. The player has these changed
 * when leveling up and spending attribute points. Enemies have these defined based on their level upon spawning. Can be
 * changed in game during execution of specific mechanics
 */
UCLASS()
class AURA_API UAuraAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	/** UObject override */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** AttributeSet override */
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	/* */

	/**
	 * Responsible for triggering the floating damage text functionality after the damage value has been calculated 
	 * @param Props Struct containing GameplayEffect application data
	 * @param CachedIncomingDamage The damage value to be shown on the screen
	 * @param bIsBlocked Whether the damage caused came from a blocked hit
	 * @param bIsCritical Whether the damage caused came from a critical hit 
	 */
	void ShowFloatingText(const FEffectProperties& Props, float CachedIncomingDamage, bool bIsBlocked, bool bIsCritical);

	/**
	 * Called when the Health attribute gets replicated
	 * @param OldHealth Previous Health attribute value
	 */
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldHealth) const;

	/**
	 * Called when the MaxHealth attribute gets replicated
	 * @param OldMaxHealth Previous MaxHealth attribute value 
	 */
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const;

	/**
	 * Called when the Mana attribute gets replicated
	 * @param OldMana Previous Mana attribute value
	 */
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldMana) const;

	/**
	 * Called when the MaxMana attribute gets replicated
	 * @param OldMaxMana Previous MaxMana attribute value
	 */
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana) const;

	/**
	 * Called when the Strength attribute gets replicated
	 * @param OldStrength Previous Strength attribute value
	 */
	UFUNCTION()
	void OnRep_Strength(const FGameplayAttributeData& OldStrength) const;

	/**
	 * Called when the Intelligence attribute gets replicated 
	 * @param OldIntelligence Previous Intelligence attribute value
	 */
	UFUNCTION()
	void OnRep_Intelligence(const FGameplayAttributeData& OldIntelligence) const;

	/**
	 * Called when the Vigor attribute gets replicated
	 * @param OldVigor Previous Vigor attribute value
	 */
	UFUNCTION()
	void OnRep_Vigor(const FGameplayAttributeData& OldVigor) const;

	/**
	 * Called when the Resilience attribute gets replicated
	 * @param OldResilience Previous Resilience attribute value
	 */
	UFUNCTION()
	void OnRep_Resilience(const FGameplayAttributeData& OldResilience) const;

	/**
	 * Called when the Armor attribute gets replicated
	 * @param OldArmor Previous Armor attribute value
	 */
	UFUNCTION()
	void OnRep_Armor(const FGameplayAttributeData& OldArmor) const;

	/**
	 * Called when the ArmorPenetration attribute gets replicated
	 * @param OldArmorPenetration Previous ArmorPenetration attribute value
	 */
	UFUNCTION()
	void OnRep_ArmorPenetration(const FGameplayAttributeData& OldArmorPenetration) const;

	/**
	 * Called when the BlockChance attribute gets replicated
	 * @param OldBlockChance Previous BlockChance attribute value
	 */
	UFUNCTION()
	void OnRep_BlockChance(const FGameplayAttributeData& OldBlockChance) const;

	/**
	 * Called when the CriticalHitChance attribute gets replicated
	 * @param OldCriticalHitChance Previous CriticalHitChance attribute value
	 */
	UFUNCTION()
	void OnRep_CriticalHitChance(const FGameplayAttributeData& OldCriticalHitChance) const;

	/**
	 * Called when the CriticalHitDamage attribute gets replicated
	 * @param OldCriticalHitDamage Previous CriticalHitDamage attribute value
	 */
	UFUNCTION()
	void OnRep_CriticalHitDamage(const FGameplayAttributeData& OldCriticalHitDamage) const;

	/**
	 * Called when the CriticalHitResistance attribute gets replicated
	 * @param OldCriticalHitResistance Previous CriticalHitResistance attribute value
	 */
	UFUNCTION()	
	void OnRep_CriticalHitResistance(const FGameplayAttributeData& OldCriticalHitResistance) const;

	/**
	 * Called when the HealthRegeneration attribute gets replicated
	 * @param OldHealthRegeneration Previous HealthRegeneration attribute value
	 */
	UFUNCTION()
	void OnRep_HealthRegeneration(const FGameplayAttributeData& OldHealthRegeneration) const;

	/**
	 * Called when the ManaRegeneration attribute gets replicated
	 * @param OldManaRegeneration Previous ManaRegeneration attribute value
	 */
	UFUNCTION()
	void OnRep_ManaRegeneration(const FGameplayAttributeData& OldManaRegeneration) const;

	/**
	 * Called when the ArcaneResistance attribute gets replicated
	 * @param OldArcaneResistance Previous ArcaneResistance attribute value
	 */
	UFUNCTION()
	void OnRep_ArcaneResistance(const FGameplayAttributeData& OldArcaneResistance) const;

	/**
	 * Called when the FireResistance attribute gets replicated
	 * @param OldFireResistance Previous FireResistance attribute value
	 */
	UFUNCTION()
	void OnRep_FireResistance(const FGameplayAttributeData& OldFireResistance) const;

	/**
	 * Called when the LightningResistance attribute gets replicated
	 * @param OldLightningResistance Previous LightningResistance attribute value
	 */
	UFUNCTION()
	void OnRep_LightningResistance(const FGameplayAttributeData& OldLightningResistance) const;

	/**
	 * Called when the PhysicalResistance attribute gets replicated
	 * @param OldPhysicalResistance Previous PhysicalResistance attribute value
	 */
	UFUNCTION()
	void OnRep_PhysicalResistance(const FGameplayAttributeData& OldPhysicalResistance) const;

	
	/*
	* Vital attributes
	*/
	
	/** The character's health. If it reached zero, the character dies */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Vital Attributes")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, Health);	

	/** The character's mana. Used for activating abilities. If less than an ability's cost, the latter cannot be activated */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana, Category = "Vital Attributes")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, Mana);	

	/*
	* Primary Attributes - These are increased by spending attribute points
	*/

	/** Increases physical damage */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Strength, Category = "Primary Attributes")
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, Strength);

	/** Increases magical damage */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Intelligence, Category = "Primary Attributes")
	FGameplayAttributeData Intelligence;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, Intelligence);

	/** Increases armor and armor penetration */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Resilience, Category = "Primary Attributes")
	FGameplayAttributeData Resilience;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, Resilience);

	/** Increases health */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Vigor, Category = "Primary Attributes")
	FGameplayAttributeData Vigor;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, Vigor);

	/*
	* Secondary Attributes - These are based on primary attributes
	*/

	/** Maximum amount of health obtainable */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Secondary Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, MaxHealth);

	/** Maximum amount of mana obtainable */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana, Category = "Secondary Attributes")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, MaxMana);

	/** Reduces incoming damage. Improves block chance */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Armor, Category = "Secondary Attributes")
	FGameplayAttributeData Armor;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, Armor);

	/** Ignores percentage of target's armor. Increases critical hit chance */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ArmorPenetration, Category = "Secondary Attributes")
	FGameplayAttributeData ArmorPenetration;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, ArmorPenetration);

	/** Chance of halving incoming damage*/
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_BlockChance, Category = "Secondary Attributes")
	FGameplayAttributeData BlockChance;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, BlockChance);

	/** Chance of causing double damage plus a critical hit bonus */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitChance, Category = "Secondary Attributes")
	FGameplayAttributeData CriticalHitChance;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, CriticalHitChance);

	/** Bonus damage added when a critical hit lands */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitDamage, Category = "Secondary Attributes")
	FGameplayAttributeData CriticalHitDamage;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, CriticalHitDamage);

	/** Reduces critical hit chance of attacking enemies */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitResistance, Category = "Secondary Attributes")
	FGameplayAttributeData CriticalHitResistance;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, CriticalHitResistance);

//TODO: Make health and mana actually regenerate
	
	/** Amount of health regenerated every 1 second */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_HealthRegeneration, Category = "Secondary Attributes")
	FGameplayAttributeData HealthRegeneration;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, HealthRegeneration);

	/** Amount of mana regenerated every 1 second */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ManaRegeneration, Category = "Secondary Attributes")
	FGameplayAttributeData ManaRegeneration;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, ManaRegeneration);

	/* 
	 * Resistances 
	 */

	/** Reduces incoming arcane damage */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ArcaneResistance, Category = "Secondary Attributes|Resistances")
	FGameplayAttributeData ArcaneResistance;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, ArcaneResistance);

	/** Reduces incoming fire damage */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_FireResistance, Category = "Secondary Attributes|Resistances")
	FGameplayAttributeData FireResistance;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, FireResistance);

	/** Reduces incoming lightning damage */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_LightningResistance, Category = "Secondary Attributes|Resistances")
	FGameplayAttributeData LightningResistance;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, LightningResistance);

	/** Reduces incoming physical damage */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_PhysicalResistance, Category = "Secondary Attributes|Resistances")
	FGameplayAttributeData PhysicalResistance;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, PhysicalResistance);

	/*
	 * Meta Attributes - Used for gameplay mechanics only
	 */

	/** Represents the actual amount to be taken from the target's health after damage calculation */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Attributes")
	FGameplayAttributeData IncomingDamage;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, IncomingDamage)

	/** Represents the amount of XP to be added to the player's XP pool after performing in game actions such as killing enemies */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Attributes")
	FGameplayAttributeData IncomingXP;
	ATTRIBUTE_ACCESSORS(UAuraAttributeSet, IncomingXP)

private:
	/**
	 * Populates the effect related struct with data upon GameplayEffect application 
	 * @param Data Generated data when a GameplayEffect is applied
	 * @param Props The populated struct
	 */
	void SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& Props) const;

	/**
	 * This function creates and sends a GameplayEvent to notify a change in the XP meta-attribute. The event is responded
	 * by the GameplayAbility Blueprint responsible for this kind of communication, in which a follow-up GameplayEffect
	 * is created that actually changes the attribute. This is done to avoid any data conflicts when trying to apply
	 * another GameplayEffect while responding to an already active one. 
	 * @param Props Struct containing the first GameplayEffect application data
	 */
	void SendXPEffect(const FEffectProperties& Props);

	/**
	 * Handles all collateral effects of receiving damage, regarding the gameplay mechanics
	 * @param Props Struct containing damage causing GameplayEffect application data
	 */	
	void HandleIncomingDamage(const FEffectProperties& Props);

	/**
	 * Handles all collateral effects of gaining XP. This is where level-up happens
	 * @param Props Struct containing GameplayEffect application data
	 */
	void HandleIncomingXP(const FEffectProperties& Props);

	/**
	 * Handles the creation and application of the dynamic GameplayEffect which debuffs targets in case of a successful debuff.
	 * Regarding GameplayEffect data, the effects are created as duration-based GameplayEffects with only 1 stack
	 *
	 * NOTE: the debuffs, as well as initial damage caused are configured on the GameplayAbility blueprints (for damage causing abilities)
	 * @param Props Struct containing damage GameplayEffect application data
	 */
	void Debuff(const FEffectProperties& Props) const;

	/** When true, indicates when the player's health must be reset to equal the MaxHealth value.
	 *
	 * This is done so that if the player levels up, their Health can be reset after the GameplayEffect which generated
	 * the level up resolves, since that same GameplayEffect is also responsible for changing the MaxHealth attribute.
	 * (see PostAttributeChange)
	 */
	bool bTopOffHealth = false;

	/** When true, indicates when the player's mana must be reset to equal the MaxMana value.
	 *
	 * This is done so that if the player levels up, their Mana can be reset after the GameplayEffect which generated
	 * the level up resolves, since that same GameplayEffect is also responsible for changing the MaxMana attribute
	 * (see PostAttributeChange)
	 */
	bool bTopOffMana = false;
};
