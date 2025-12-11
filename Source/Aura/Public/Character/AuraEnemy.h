// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Character/AuraCharacterBase.h"
#include "Interaction/HighlightInterface.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "AuraEnemy.generated.h"

class UWidgetComponent;
class UGameplayAbility;
class UBehaviorTree;
class AAuraAIController;

/**
 * Class that provides native functionalities which are specific for the different enemy types in the game.
 * 
 * Mainly, that would mean AI setup
 */
UCLASS()
class AURA_API AAuraEnemy : public AAuraCharacterBase, public IHighlightInterface
{
	GENERATED_BODY()

public:
	AAuraEnemy();

	/** Sets the enemy's level manually */
	void SetLevel(const int32 InLevel) { Level = InLevel; }

	/** Sets the enemy's RPG class */
	void SetCharacterRole(const ECharacterRole InCharacterRole) { CharacterRole = InCharacterRole; }

	/**
	 * Highlight interface
	 */
	virtual void HighlightActor_Implementation() override;
	virtual void UnhighlightActor_Implementation() override;

	/**
	 * Combat interface
	 */	
	virtual int32 GetCharacterLevel_Implementation() const override { return Level; }
	virtual void Die(const FVector& DeathImpulse) override;
	virtual AActor* GetCombatTarget_Implementation() const override;
	virtual void SetCombatTarget_Implementation(AActor* InCombatTarget) override;
	virtual void SetIsShocking_Implementation(const bool InShocking) override;
	
	/**
	 * (RegisterGameplayTagEvent callback) Handles the Behavior tree when hit by an attack	 
	 */
	void HitReactTagReceived(FGameplayTag EventTag, int32 TagCount);

	/** ACharacter class override */
	virtual void PossessedBy(AController* NewController) override;

	/** RPC to change the blackboard Shocking variable */
	UFUNCTION(Server, Reliable)
	void ServerSetBlackboardShocking(const bool InShocking);
	
	/** Calls bound functions when there's a change in the enemy's health attribute */
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnHealthChanged;

	/** Calls bound functions when there's a change in the enemy's max health attribute */
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxHealthChanged;

	/** Blackboard variable to indicate if the enemy is playing a hit react animation */
	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	bool bHitReacting;

	/** Time to wait to actually be destroyed */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Combat")
	float DeadSpan = 5.f;

protected:
	virtual void BeginPlay() override;

	/** AAuraCharacterBase override */
	virtual void InitAbilitySystemComponentActorInfo() override;
	virtual void InitializeDefaultAttributes() const override;
	virtual void MulticastHandleDeath_Implementation(const FVector& DeathImpulse) override;
	/* */

	/**
	 * Effects to be activated when spawning other characters (summon spell)
	 */
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	void PlaySpawnEffect();

	/**
	 * Handles loot spawning upon death
	 */
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	void SpawnLoot();

	/**
	 * (RegisterGameplayTagEvent callback) handles stun mechanic
	 */
	virtual void OnStunTagChanged(const FGameplayTag CallbackTag, int32 NewCount) override;

	/** The enemy's level */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Game Properties")
	int32 Level = 1;	

	/** The enemy's health bar widget */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;

	/** The enemy's behavior tree to be used by the controller */
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	/** The AIController to drive the enemy's actions */
	UPROPERTY()
	TObjectPtr<AAuraAIController> EnemyController;

	/** Reference to the actor the enemy is currently targetting. Used on the blackboard as well */
	AActor* CombatTarget;	
};
