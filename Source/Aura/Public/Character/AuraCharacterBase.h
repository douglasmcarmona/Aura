#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interaction/CombatInterface.h"
#include "AuraCharacterBase.generated.h"

class UPassiveNiagaraComponent;
class UDebuffNiagaraComponent;
class UAbilitySystemComponent;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;
class UAnimMontage;
class UNiagaraSystem;

/**
 * Base class that contains functionalities shared between the player character and enemies
 */
 
UCLASS(Abstract)
class AURA_API AAuraCharacterBase : public ACharacter, public IAbilitySystemInterface, public ICombatInterface
{
	GENERATED_BODY()

public:
	AAuraCharacterBase();
	virtual void Tick(float DeltaTime) override;

	/**
	 * AbilitySystemInterface
	 */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/* */

	/**
	 * Handy function to get the character's AttributeSet property
	 * @return the AttributeSet used by the character
	 */
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
	
	/**
	 * CombatInterface 
	 */
	virtual FVector GetCombatSocketLocation_Implementation(const FGameplayTag& CombatSocketTag) const override;
	virtual UAnimMontage* GetHitReactMontage_Implementation() override;
	virtual void Die(const FVector& DeathImpulse) override;
	virtual bool IsDead_Implementation() const override;
	virtual AActor* GetAvatar_Implementation() override;
	virtual TArray<FTaggedMontage> GetAttackMontages_Implementation() const override;
	virtual UNiagaraSystem* GetBloodEffect_Implementation() const override;
	virtual FTaggedMontage GetTaggedMontageByMontageTag_Implementation(const FGameplayTag& MontageTag) const override;
	virtual int32 GetMinionCount_Implementation() const override;
	virtual void AddToMinionCount_Implementation(int32 Amount) override;
	virtual int32 GetMinionResummonThreshold_Implementation() const override;
	virtual ECharacterRole GetCharacterRole_Implementation() const override;
	virtual FOnASCRegistered& GetOnASCRegisteredDelegate() override;
	virtual FOnDeath& GetOnDeathDelegate() override;
	virtual FOnDamageReceived& GetOnDamageReceivedDelegate() override;
	virtual USkeletalMeshComponent* GetWeapon_Implementation() override;
	virtual bool GetIsShocking_Implementation() const override;
	virtual void SetIsShocking_Implementation(const bool InShocking) override;
	/* */

	/**
	 * Handles the Death event of a character
	 * @param DeathImpulse the force to be applied to itself upon death
	 */
	UFUNCTION(NetMulticast, Reliable)
	virtual void MulticastHandleDeath(const FVector& DeathImpulse);

	/**
	 * Handles dissolve effect
	 * @param DynamicMaterialInstance the dynamic material manipulated to create the effect 
	 */
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void StartMeshDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);

	/**
	 * Handles dissolve effect
	 * @param DynamicMaterialInstance the dynamic material manipulated to create the effect 
	 */
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void StartWeaponDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);

	// Overriden to broadcast the OnDamageReceived delegate
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

protected:	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	/**
	 * Sets its GAS related member variables and other startup settings as well. Players and enemies have access to these
	 * variables when they're valid in different ways, so each child class is responsible for handling this configuration.
	 * 
	 * By the end of this function, the character should have a valid reference to its AbilitySystemComponent
	 */
	virtual void InitAbilitySystemComponentActorInfo() {};

	/**
	 * Handy function apply a GameplayEffect to self. Abstracts initial setting needed to do so
	 * @param EffectClass The GameplayEffect to be applied
	 * @param Level The level at which the effect must be applied
	 */
	void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> EffectClass, float Level) const;

	/**
	 * Sets AttributeSet attributes to their initial values
	 */
	virtual void InitializeDefaultAttributes() const {}

	/**
	 * Gives characters the abilities they start the game with
	 */
	void AddStartupAbilities() const;

	/**
	 * Dissolves the character upon death
	 */
	virtual void Dissolve();

	UFUNCTION()
	virtual void OnRep_Stunned() {}

	UFUNCTION()
	virtual void OnRep_IsBurning() {}

	/**
	 * (RegisterGameplayEventTag callback) Handles stun debuff mechanic
	 * @param CallbackTag 
	 * @param NewCount 
	 */
	virtual void OnStunTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

	/**
	 * The character's AbilitySystemComponent. Handles GameplayEffect application, ability activation and other gameplay
	 * mechanics that involve those objects.
	 *
	 * Player characters access this on PlayerState, since this object cannot be destroyed even if the player is, whereas
	 * enemies construct it by themselves, for it doesn't need to have its state tracked on those characters.
	 */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	/**
	 * The character's AttributeSet. Contains all attributes the character has, as defined for the game, such as Health,
	 * Mana, Strength, Intelligence etc. 
	 */
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;

	/**
	 * The character's RPG class. Useful for giving characters their default attributes, abilities and to define their
	 * leveling up progress (i.e., how much the attributes are improved from one level to another)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Game Properties")
	ECharacterRole CharacterRole;

	/** The character's weapon used to cause damage */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<USkeletalMeshComponent> Weapon;

	/** The particle effect to be activated when the character is affected by the burn debuff */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UDebuffNiagaraComponent> BurnNiagaraComponent;

	/** The particle effect to be activated when the character is affected by the stun debuff */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UDebuffNiagaraComponent> StunNiagaraComponent;

	/** The particle effect to be activated when the character activates the Halo of Protection spell */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPassiveNiagaraComponent> HaloOfProtectionNiagaraComponent;

	/** The particle effect to be activated when the character activates the Life Siphon spell */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPassiveNiagaraComponent> LifeSiphonNiagaraComponent;

	/** The particle effect to be activated when the character activates the Mana Siphon spell */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPassiveNiagaraComponent> ManaSiphonNiagaraComponent;

	/** The root component of passive spell particle effects */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> PassiveSpellEffectAttachComponent;

	/** The socket used to trigger a damage application event (melee attack, spell cast) */
	UPROPERTY(EditAnywhere, Category = "Combat")
	TArray<FTaggedSocket> CombatSockets;

	/** The active abilities the character starts the game with. Given to the character in AddStartupAbilities */
	UPROPERTY(EditAnywhere, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

	/** The passive abilities the character starts the game with. Given to the character in AddStartupAbilities */
	UPROPERTY(EditAnywhere, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupPassiveAbilities;	

	/** The animation to be played when the character is hit by an attack */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontage;

	/** All possible animations to be played when the character performs a attack action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<FTaggedMontage> AttackMontages;

	/** The materials used to create the dissolve effect on the character's body */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UMaterialInstance> DissolveMaterialInstance;

	/** The materials used to create the dissolve effect on the character's weapon */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UMaterialInstance> WeaponDissolveMaterialInstance;

	/** The particle effect to be played when the character is hit by a melee attack */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual Effects")
	TObjectPtr<UNiagaraSystem> BloodEffect;

	// Related to the ExecuteSpawnRoutine function
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual Effects")
	bool bSpawnWithEffect = false;

	/** The sound effect to be played when the character dies */
	UPROPERTY(EditAnywhere, Category = "Sound Effects")
	TObjectPtr<USoundBase> DeathSound;

	/** The number of summoned minions currently alive */
	UPROPERTY(BlueprintReadOnly)
	int32 MinionCount = 0;
	
	FOnASCRegistered OnASCRegistered;
	
	UPROPERTY(BlueprintAssignable)
	FOnDeath OnDeath;

	FOnDamageReceived OnDamageReceived;

	/** Whether or not this character is dead */
	bool bDead = false;

	/** Whether or not this character is debuffed with stun */
	UPROPERTY(ReplicatedUsing=OnRep_Stunned, BlueprintReadOnly)
	bool bIsStunned = false;

	/** Whether or not this character is debuffed with burn */
	UPROPERTY(ReplicatedUsing=OnRep_IsBurning, BlueprintReadOnly)
	bool bIsBurning = false;

	/** Whether or not this character is debuffed with shock */
	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsShocking = false;

	/** The character's walk speed */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float BaseWalkSpeed = 600.f;

	/** Whether or not the character should be in an animation loop when casting a spell */
	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bInShockLoop = false;
};
