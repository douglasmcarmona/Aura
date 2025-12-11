// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/Data/CharacterRoleInfo.h"
#include "CombatInterface.generated.h"

class UAbilitySystemComponent;
class UAnimMontage;
class UNiagaraSystem;
class USoundBase;

/**
 * Calls bound functions when the character's AbilitySystemComponent becomes valid
 */
DECLARE_MULTICAST_DELEGATE_OneParam(FOnASCRegistered, UAbilitySystemComponent*);

/**
 * Calls bound functions when the character dies
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeath, AActor*, DeadActor);

/**
 * Calls bound functions when the character takes damage
 */
DECLARE_MULTICAST_DELEGATE_OneParam(FOnDamageReceived, float);

UENUM(BlueprintType)
enum class EHitCondition : uint8
{
	EHC_NormalHit UMETA(DisplayName = "Normal Hit"),
	EHC_BlockedHit UMETA(DisplayName = "Block"),
	EHC_CriticalHit UMETA(DisplayName = "Critical"),
	EHC_BlockedCriticalHit UMETA(DisplayName = "Blocked Critical")
};

UENUM(BlueprintType)
enum class ESocketOrigin : uint8
{
	ESO_Character UMETA(DisplayName = "Character"),
	ESO_Weapon UMETA(DisplayName = "Weapon")
};

/**
 * Designed to allow animation montages to be identified by GameplayTags. In other words, allows selecting what montages
 * should be played at a given time through the GameplayTags given
 */
USTRUCT(BlueprintType)
struct FTaggedMontage
{
	GENERATED_BODY()

	/** The actual montage */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimMontage> Montage = nullptr;

	/** The GameplayTag which identifies the montage */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag MontageTag;

	/** Useful for finding a socket that can be used in this montage for additional game logic, for it's a TaggedSocket */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag SocketTag;

	/** A sound to be played at a specific time within the montage duration window */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USoundBase> ImpactSound;
};

/**
 * Struct that enables combat sockets to be identified also by a GameplayTag
 */
USTRUCT(BlueprintType)
struct FTaggedSocket
{
	GENERATED_BODY()

	/** The GameplayTag which identifies the socket */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag SocketTag;

	/** The name of the socket */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName SocketName;

	/** The socket's origin. Identifies what SkeletalMesh it actually belongs to */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	ESocketOrigin SocketOrigin = ESocketOrigin::ESO_Character;
};

UINTERFACE(MinimalAPI, BlueprintType)
class UCombatInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface that provides handy functionalities regarding combat mechanics 
 */
class AURA_API ICombatInterface
{
	GENERATED_BODY()
	
public:
	/**
	 * Gets the character's level (as in common RPG mechanic, not the world the character is currently on).
	 * The level property itself is not on the character base class because players and enemies have that information at different places. 
	 * @return The character's level
	 */
	UFUNCTION(BlueprintNativeEvent)
	int32 GetCharacterLevel() const;

	/**
	 * Returns the location of the combat socket, since a character can cause damage by melee or ranged attacks
	 * @param CombatSocketTag The GameplayTag used to identify the socket
	 * @return The location of the socket used in attacks
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	FVector GetCombatSocketLocation(const FGameplayTag& CombatSocketTag) const;

	/**
	 * Gets Weapon property
	 * @return The SkeletalMeshComponent added as the character's weapon
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	USkeletalMeshComponent* GetWeapon();

	/**
	 * Gets HitReactMontage property
	 * @return The Montage to be played when the character is hit by an attack
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	UAnimMontage* GetHitReactMontage();

	/**
	 * Gets CombatTarget property 
	 * @return The current target of that character
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	AActor* GetCombatTarget() const;

	/**
	 * Gets AttackMontages array 
	 * @return An array of all possible montages to be played when a character performs an attack
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	TArray<FTaggedMontage> GetAttackMontages() const;

	/**
	 * Gets a TaggedMontage which is identified by a GameplayTag
	 * @param MontageTag The tag which is used as index
	 * @return A TaggedMontage that has the input parameter tag as its MontageTag
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	FTaggedMontage GetTaggedMontageByMontageTag(const FGameplayTag& MontageTag) const;

	/**
	 * Gets the blood effect particle component
	 * @return The particle effect to be played when an attack hits
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	UNiagaraSystem* GetBloodEffect() const;

	/**
	 * Gets CharacterCombatClass property
	 * @return the character's RPG class
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	ECharacterRole GetCharacterRole() const;

	/**
	 * Used by a character to check the number of spawned minions it currently controls  
	 * @return The number of minions currently alive 
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	int32 GetMinionCount() const;

	/**
	 * If a character's minion count drops to this number, it can then summon minions again, up to the maximum number set.
	 * In other words, the character will always try to have its minion count equal to the max, but it can only summon more
	 * minions if its current minion count is equal to or less than this number
	 * @return The minion count at which the character can then summon more minions again
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	int32 GetMinionResummonThreshold() const;

	/**
	* Checks if the character has met the conditions to be considered as dead     
	*/
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool IsDead() const;

	/**
	 * Sets CombatTarget property
	 * @param InCombatTarget the new target the character has
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SetCombatTarget(AActor* InCombatTarget);
	
	/**
	 * Sets the target of the character's motion warping mechanic (warps only the rotation by the facing method)
	 * @param TargetLocation The location of the target actor
	 */
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	void SetFacingWarpTarget(const FVector& TargetLocation);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	AActor* GetAvatar();

	/**
	 * Increment MinionCount value
	 * @param Amount the amount of minions to be added to the counter
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void AddToMinionCount(int32 Amount);

	/**
	 * Provides a starting point to execute any custom functionality when spawning characters
	 */
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void ExecuteSpawnRoutine();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void GainXP(int32 XP);

	/**
	 * Starts the death mechanic
	 * @param DeathImpulse The force to be applied to itself when receiving the killing blow
	 */
	virtual void Die(const FVector& DeathImpulse) = 0;

	/**
	 * Handy function to return the OnASCRegistered delegate which might exist on an implementing class  
	 * @return The delegate which calls bound functions when a character's AbilitySystemComponent becomes valid
	 */
	virtual FOnASCRegistered& GetOnASCRegisteredDelegate() = 0;

	/**
	 * Handy function to return the OnDeath delegate which might exist on an implementing class  
	 * @return The delegate which calls bound functions when a character dies
	 */
	virtual FOnDeath& GetOnDeathDelegate() = 0;

	/**
	 * Handy function to return the delegate which might exist on an implementing class  
	 * @return The delegate which calls bound functions when a character takes damage
	 */
	virtual FOnDamageReceived& GetOnDamageReceivedDelegate() = 0;

	/**
	 * Handy function to return value used in Animation Blueprints, when dealing with debuff events 
	 * @return whether or not the character is being shocked
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool GetIsShocking() const;

	/**
	 * Handy function to set the value used in Animation Blueprints, when dealing with debuff events 
	 * @param InShocking Whether or not the character is being shocked
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SetIsShocking(const bool InShocking);

	/**
	 * Handy function to set the value used in Animation Blueprints, when dealing with spell casting 
	 * @param InLoop Whether or not the character is casting a shock spell (continuous cast)
	 */
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetInShockLoop(const bool InLoop);
};
