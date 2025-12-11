// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AuraAbilitySystemComponent.generated.h"

class ULoadScreenSaveGame;
class UAbilityInfo;

/**
 * Calls bound functions when a GameplayEffect is applied
 * @param FGameplayTagContainer A const reference to a container containing all GameplayTags the applied GameplayEffect has 
 */
DECLARE_MULTICAST_DELEGATE_OneParam(FEffectAssetTagsReceived, const FGameplayTagContainer&)

/**
 * Calls bound functions when the character's gameplay abilities are given upon game start
 */
DECLARE_MULTICAST_DELEGATE(FAbilitiesGiven);

/**
 * Designed to execute delegate functions for each activable ability
 * @param FGameplayAbilitySpec Each ability in the ActivableAbilities array
 */ 
DECLARE_DELEGATE_OneParam(FForEachAbility, const FGameplayAbilitySpec&);

/**
 * Calls bound functions when a GameplayAbility has its status changed
 * @param FGameplayTag(1) The GameplayTag which identifies the ability
 * @param FGameplayTag(2) The GameplayTag which identifies the ability's new status
 * @param int32 The ability's level
 * @param bool Whether the ability has been unlocked
 */
DECLARE_MULTICAST_DELEGATE_FourParams(FAbilityStatusChanged, const FGameplayTag&, const FGameplayTag&, int32, bool);

/**
 * Calls bound functions when an ability has been equipped (has been assigned to an input)
 * @param FGameplayTag(1) The GameplayTag which identifies the ability 
 * @param FGameplayTag(2) The GameplayTag which identifies the ability's status
 * @param FGameplayTag(3) The GameplayTag identifying the input that the ability has been assigned onto  
 * @param FGameplayTag(4) The GameplayTag which identifies the previous input the ability was assigned onto.
 *	If the ability wasn't equipped before, this tag is invalid
 */
DECLARE_MULTICAST_DELEGATE_FourParams(FAbilityEquipped, const FGameplayTag&, const FGameplayTag&, const FGameplayTag&, const FGameplayTag&);

/**
 * Calls bound functions when a passive spell has been deactivated
 * @param FGameplayTag The GameplayTag which identifies the spell (GameplayAbility)
 */
DECLARE_MULTICAST_DELEGATE_OneParam(FPassiveAbilityDeactivated, const FGameplayTag&);

/**
 * Calls bound functions when a passive spell has its activation status changed
 * @param FGameplayTag The GameplayTag which identifies the spell (GameplayAbility)
 * @param bool True if the spell has been activated. False if it's been deactivated
 */
DECLARE_MULTICAST_DELEGATE_TwoParams(FPassiveSpellActiveStatusChanged, const FGameplayTag&, const bool);

DECLARE_MULTICAST_DELEGATE_OneParam(FOnAbilityActivated, const FGameplayTag&);

/**
 * Custom AbilitySystemComponent (ASC) class. Will handle all logic regarding the game's character abilities and effects applied
 * to them.
 */

// TODO Set a standard name to refer to inputs (slot)

UCLASS()
class AURA_API UAuraAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	/**
	 * Called when the ActorInfo (ASC's owner and avatar actors) has been set 
	 */
	void AbilityActorInfoSet();

	/**
	 * Gives the character their startup abilities when a new game starts
	 * @param AbilityClasses The GameplayAbility array with the startup abilities 
	 */
	void AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& AbilityClasses);

	/**
	 * Gives the character their passive startup abilities when a new game starts
	 * @param PassiveAbilityClasses The GameplayAbility array with the passive startup abilities 
	 */
	void AddCharacterPassiveAbilities(const TArray<TSubclassOf<UGameplayAbility>>& PassiveAbilityClasses);

	/**
	 * Loads up and gives the character all abilities from the saved game data   
	 * @param SaveData The SaveGame object containing the saved game data
	 */
	void AddCharacterAbilitiesFromSaveData(const ULoadScreenSaveGame* SaveData);

	/**
	 * Handles the event of pressing an input button
	 * @param InputTag The GameplayTag which identifies the input that has been pressed
	 */
	void AbilityInputPressed(const FGameplayTag& InputTag);

	/**
	 * Handles the event of holding an input button
	 * @param InputTag The GameplayTag which identifies the input being held
	 */
	void AbilityInputHeld(const FGameplayTag& InputTag);

	/**
	 * Handles the event of releasing an input button
	 * @param InputTag The GameplayTag which identifies the input that has been released
	 */
	void AbilityInputReleased(const FGameplayTag& InputTag);

	/**
	 * Gets the number of spells (abilities) the character can use that cause a given damage type. Used in damage calculation
	 * @param DamageTypeTag The GameplayTag which identifies the type of damage the spell causes
	 * @return The number of spells that cause the given damage type
	 */
	int32 GetSpellCountByDamageTypeTag(const FGameplayTag& DamageTypeTag) const;

	/**
	 * Executes a delegate function on each activable ability the character has in the array 
	 * @param Delegate The delegate function to be executed
	 */
	void ForEachAbility(const FForEachAbility& Delegate);

	/**
	 * Handy function to get a GameplayTag which identifies a given ability
	 * @param AbilitySpec The GameplayAbilitySpec of the given ability
	 * @return The ability's GameplayTag
	 */
	static FGameplayTag GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);

	/**
	 * Handy function to get the input GameplayTag which a given equipped ability is currently assigned to
	 * @param AbilitySpec The GameplayAbilitySpec of the given ability
	 * @return The GameplayTag which identifies the input
	 */
	static FGameplayTag GetAbilityInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);

	/**
	 * Handy function to get the GameplayTag which identifies in what status the given ability currently is
	 * @param AbilitySpec The GameplayAbilitySpec of the given ability
	 * @return The GameplayTag which identifies the status
	 */
	static FGameplayTag GetAbilityStatusTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);

	/**
	 * Handy function to get the GameplayTag which identifies in what status the given ability currently is
	 * @param AbilityTag The GameplayTag which identifies the ability 
	 * @return The GameplayTag which identifies the status
	 */
	FGameplayTag GetAbilityStatusTagFromAbilityTag(const FGameplayTag& AbilityTag);

	/**
	 * Handy function to get the input GameplayTag which a given equipped ability is currently assigned to
	 * @param AbilityTag The GameplayTag which identifies the ability 
	 * @return The GameplayTag which identifies the input
	 */
	FGameplayTag GetAbilityInputTagFromAbilityTag(const FGameplayTag& AbilityTag);

	/**
	 * Handy function to get the GameplayAbilitySpec identified by the given GameplayTag
	 * @param AbilityTag The GameplayTag which identifies the ability
	 * @return The GameplayAbilitySpec related to the GameplayAbility
	 */
	FGameplayAbilitySpec* GetSpecFromAbilityTag(const FGameplayTag& AbilityTag);

	/**
	 * Handy function to get the GameplayAbilitySpec currently equipped on the given input
	 * @param Slot The GameplayTag which identifies the input
	 * @return The GameplayAbilitySpec related to the GameplayAbility
	 */
	FGameplayAbilitySpec* GetSpecFromSlot(const FGameplayTag& Slot);

	/**
	 * Checks if the given GameplayAbility is a passive Ability
	 * @param AbilitySpec The GameplayAbilitySpec to be checked
	 * @return True if it's a passive ability. False otherwise
	 */
	bool IsPassiveAbility(const FGameplayAbilitySpec& AbilitySpec) const;

	/**
	 * Checks if the given input has an ability assigned to it
	 * @param Slot The GammeplayTag which identifies the input
	 * @return True if there's an ability assigned to the input. False otherwise
	 */
	bool SlotIsEmpty(const FGameplayTag& Slot);

	/**
	 * Checks if the given ability is assigned to the given input
	 * @param Spec The GameplayAbilitySpec related to the ability
	 * @param Slot The GameplayTag which identifies the input 
	 * @return True if the ability is assigned to the given input. False otherwise
	 */
	static bool AbilityHasSlot(const FGameplayAbilitySpec* Spec, const FGameplayTag& Slot);

	/**
	 * Checks if the given ability is assigned to an input (is equipped)
	 * @param Spec The GameplayAbilitySpec related to the ability 
	 * @return True if the ability is assigned to an input. False otherwise
	 */
	static bool AbilityHasAnySlot(const FGameplayAbilitySpec& Spec);

	/**
	 * Increases the value of a given attribute
	 * @param AttributeTag The GameplayTag which identifies the attribute
	 */
	void UpgradeAttribute(const FGameplayTag& AttributeTag);

	/**
	 * This function is responsible for checking the player's current level and giving them new abilities if that level
	 * has reached the level requirement of those abilities. In other words, some abilities cannot be available to the player
	 * while they are at a level below the required. When that level is reached, those abilities become available.
	 *
	 * The player still has to spend spell points to actually unlock the spell for equipping and usage. 
	 * @param Level The player's current level
	 */
	void UpdateAbilityStatuses(int32 Level);

	/**
	 * Gets descriptions about an ability, given its current level and next level
	 * @param AbilityTag The GameplayTag which identifies the ability 
	 * @param OutDescription Output parameter that stores the description of the current level
	 * @param OutNextLevelDescription Output parameter that stored the description of the next level
	 * @param AbilityInfo The AbilityInfo DataAsset. Contains the ability's level requirement that is shown for currently unavailable abilities
	 * @return True if the ability is available. False otherwise
	 */
	bool GetDescriptionsByAbilityTag(const FGameplayTag& AbilityTag, FString& OutDescription, FString& OutNextLevelDescription, const UAbilityInfo* AbilityInfo);

	/**
	 * Unassigns an ability from its current input
	 * @param AbilitySpec The GameplayAbilitySpec related to the ability
	 */
	static void ClearSlotFromAbilitySpec(FGameplayAbilitySpec* AbilitySpec);

	/**
	 * Unassigns any ability from a given input
	 * @param Slot The GameplayTag which identifies the input
	 */
	void ClearSlot(const FGameplayTag& Slot);

	/**
	 * (Server RPC) Handles the actual increase in an attribute
	 * @param AttributeTag The GameplayTag which identifies the attribute
	 */
	UFUNCTION(Server, Reliable)
	void ServerUpgradeAttribute(const FGameplayTag& AttributeTag);

	/**
	 * (Server RPC) Handles the spell point spending mechanic. Increases the level of an already unlocked ability or
	 * unlocks an eligible one (see UpdateAbilityStatuses for the logic about making abilities eligible)
	 * @param AbilityTag The GameplayTag which identifies the ability the spell point will be spent on
	 */
	UFUNCTION(Server, Reliable)
	void ServerSpendSpellPoint(const FGameplayTag& AbilityTag);

	/**
	 * (Server RPC) Handles the spell equipping mechanic. That is, assigning an ability to an input. 
	 * @param AbilityTag The GameplayTag which identifies the ability to be equipped
	 * @param Slot The GameplayTag which identifies the input the ability will be assigned to
	 */
	UFUNCTION(Server, Reliable)
	void ServerEquipAbility(const FGameplayTag& AbilityTag, const FGameplayTag& Slot);

	/**
	 * (Client RPC) Notifies client machines about the equipping of an ability. Needed for HUD updates
	 * @param AbilityTag The GameplayTag which identifies the ability equipped
	 * @param StatusTag The GameplayTag which identifies the status of the ability (really, that will always be Equipped)
	 * @param Slot The GameplayTag which identifies the input the ability was assigned to
	 * @param PreviousSlot The GameplayTag which identifies the input the ability was previously assigned to
	 */
	UFUNCTION(Client, Reliable)
	void ClientEquipAbility(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot);

	/**
	 * (Server and client RPC) Notifies all machines on the network that a passive spell has its active status changed.
	 * (it's used mainly to sign activation or deactivation of the spell particle effects) 
	 * @param AbilityTag The GameplayTag which identifies the ability (spell) 
	 * @param bActivateDeactivate True to activate the effects. False to deactivate
	 */
	UFUNCTION(NetMulticast, Unreliable)
	void MulticastChangePassiveSpellEffectActiveStatus(const FGameplayTag& AbilityTag, const bool bActivateDeactivate);
	
	FEffectAssetTagsReceived OnEffectAssetTagsReceived;
	FAbilitiesGiven OnAbilitiesGiven;
	FAbilityStatusChanged OnAbilityStatusChanged;
	FAbilityEquipped OnAbilityEquipped;
	FPassiveAbilityDeactivated OnPassiveAbilityDeactivated;
	FPassiveSpellActiveStatusChanged OnPassiveSpellActiveStatusChanged;
	FOnAbilityActivated OnAbilityActivated;
	bool bStartupAbilitiesGiven = false;

protected:
	/**
	 * (Client RPC / OnGameplayEffectAppliedDelegateToSelf callback) Notifies the client about a GameplayEffect application.
	 * Sends the GameplayTags related to that effect
	 * @param AbilitySystemComponent The target ASC of the effect (in this callback, resolves to this)
	 * @param EffectSpec The GameplayEffectSpec related to the GameplayEffect applied
	 * @param ActiveEffectHandle The ActiveGameplayEffectHandle related to the GameplayEffect applied (does not apply for instant effects)
	 */
	UFUNCTION(Client, Reliable)
	void ClientEffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle);

	/**
	 * (Client RPC) Notifies the client about an ability that had its status changed (needed for HUD updates)
	 * @param AbilityTag The GameplayTag which identifies the status-changed ability 
	 * @param StatusTag The GameplayTag which identifies the new status of the ability
	 * @param AbilityLevel The ability's level
	 * @param bSpellUnlocked True if the ability has been unlocked. False otherwise
	 */
	UFUNCTION(Client, Reliable)
	void ClientUpdateAbilityStatus(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel, bool bSpellUnlocked);

	/**
	 * AbilitySystemComponent override
	 */
	virtual void OnRep_ActivateAbilities() override;

};
