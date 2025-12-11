// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "AuraPlayerState.generated.h"

class ULevelUpInfo;
class UAbilitySystemComponent;
class UAttributeSet;

/**
 * Calls bound functions when a player stat has its level changed (player stat being the player's persistent properties,
 * such as xp, attribute points, etc. These can't be defined as attributes, for that matter, since those are common to enemies as well)
 * @param PlayerStatValue(int32) The updated number of the player stat
 */
DECLARE_MULTICAST_DELEGATE_OneParam(FOnPlayerStatChanged, int32);

/**
 * Calls bound functions when the player level is updated. Although the level is a player stat, we need an additional bool
 * parameter here to indicate if the update is provided by an actual level up happening in game or is a manual set (which
 * can only be done by a game load up).
 */
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnPlayerLevelChanged, int32, bool);

/**
 * Custom PlayerState class. Contains all important data about the current state of the player, such as their level,
 * attribute points, spell points and experience points.
 *
 * It's also where the player's AbilitySystemComponent and AttributeSet are actually created.
 */
UCLASS()
class AURA_API AAuraPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AAuraPlayerState();

	/** AbilitySystemInterface */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/** Returns the player's AttributeSet */
	FORCEINLINE UAttributeSet* GetAttributeSet() const { return AttributeSet; }

	/** Returns the player's current level */
	FORCEINLINE int32 GetPlayerLevel() const { return Level; }

	/** Returns the player's current XP */
	FORCEINLINE int32 GetXP() const { return XP; }

	/** Returns the player's current attribute points count */
	FORCEINLINE int32 GetAttributePoints() const { return AttributePoints; }

	/** Returns the player's current attribute points count */
	FORCEINLINE int32 GetSpellPoints() const { return SpellPoints; }

	/** Sets the player's XP manually. Should only be used when loading game data from disk */
	void SetXP(int32 InXP);

	/** Sets the player's level manually. Should only be used when loading game data from disk */
	void SetLevel(int32 InLevel);

	/** Sets the player's attribute points manually. Should only be used when loading game data from disk */
	void SetAttributePoints(int32 InAttributePoints);

	/** Sets the player's spell points manually. Should only be used when loading game data from disk */
	void SetSpellPoints(int32 InSpellPoints);

	/** Makes player gain XP. Used when killing enemies and successfully performing other actions */
	void AddToXP(int32 InXP);

	/** Makes player gain levels. Should only be used when reaching XP thresholds */
	void AddToLevel(int32 InLevel);

	/** Makes player gain attribute points */
	void AddToAttributePoints(int32 InAttributePoints);

	/** Makes player gain spell points */
	void AddToSpellPoints(int32 InSpellPoints);

	FOnPlayerLevelChanged OnLevelChanged;
	FOnPlayerStatChanged OnXPChanged;
	FOnPlayerStatChanged OnAttributePointsChanged;
	FOnPlayerStatChanged OnSpellPointsChanged;

	/** Data asset consulted when performing a level up */
	UPROPERTY(EditDefaultsOnly, Category="Data|LevelProgression")
	TObjectPtr<ULevelUpInfo> LevelUpInfo;
	
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** The player's AbilitySystemComponent. This is where it's actually constructed */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	/** The player's AttributeSet. This is where it's actually constructed */
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;

private:
	/** Called when the Level property is replicated */
	UFUNCTION()
	void OnRep_Level(int32 OldLevel) const;

	/** Called when the XP property is replicated */
	UFUNCTION()
	void OnRep_XP(int32 OldXP) const;

	/** Called when the AttributePoints property is replicated */
	UFUNCTION()
	void OnRep_AttributePoints(int32 OldAttributePoints) const;

	/** Called when the SpellPoints property is replicated */
	UFUNCTION()
	void OnRep_SpellPoints(int32 OldSpellPoints) const;

	/** The player's level in the game. Used to adjust their attributes and make new spells available */
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_Level)
	int32 Level = 1;

	/** The player's attribute points available. These are spent to increase attribute values */
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_AttributePoints)
	int32 AttributePoints = 0;

	/** The player's attribute points available. These are spent to unlock and upgrade spells */
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_SpellPoints)
	int32 SpellPoints = 0;

	/** The player's total XP gained so far */
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_XP)
	int32 XP = 0;
};
