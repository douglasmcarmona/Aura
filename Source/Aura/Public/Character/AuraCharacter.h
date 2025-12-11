// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Character/AuraCharacterBase.h"
#include "Interaction/PlayerInterface.h"
#include "AuraCharacter.generated.h"

#define GET_AURA_PLAYER_STATE_CHECKED \
	AAuraPlayerState* AuraPlayerState = GetPlayerState<AAuraPlayerState>(); \
	check(AuraPlayerState);

class USpringArmComponent;
class UCameraComponent;
class UNiagaraComponent;
class UGameplayEffect;
class UAbilityInfo;

/**
 * Class that provides native functionality to the player's character class
 */
UCLASS()
class AURA_API AAuraCharacter : public AAuraCharacterBase, public IPlayerInterface
{
	GENERATED_BODY()

public:
	AAuraCharacter();

	/** ACharacter class override */
	virtual void PossessedBy(AController* NewController) override;

	/** Called when the PlayerState property is replicated */
	virtual void OnRep_PlayerState() override;

	/**
	 * Combat Interface
	 */
	
	virtual int32 GetCharacterLevel_Implementation() const override;
	/* */

	/**
	 * Player Interface	  
	 */
	
	virtual int32 GetXP_Implementation() const override;
	virtual int32 GetAttributePointsRewardForLevel_Implementation(int32 Level) const override;
	virtual int32 GetSpellPointsRewardForLevel_Implementation(int32 Level) const override;
	virtual void AddToXP_Implementation(int32 InXP) override;
	virtual void AddToLevel_Implementation(int32 InLevel) override;
	virtual void AddToAttributePoints_Implementation(int32 InAttributePoints) override;
	virtual void AddToSpellPoints_Implementation(int32 InSpellPoints) override;
	virtual void LevelUp_Implementation() override;
	virtual int32 FindLevelForXP_Implementation(int32 Level) const override;
	virtual int32 GetAttributePoints_Implementation() override;
	virtual int32 GetSpellPoints_Implementation() override;
	virtual void ShowMagicCircle_Implementation() override;
	virtual void HideMagicCircle_Implementation() override;
	virtual void SetMagicCircleMaterial_Implementation(UMaterialInterface* InMagicCircleMaterial) override;
	virtual void SaveProgress_Implementation(const FName& CheckpointTag) override;
	
	/* */

	/** AAuraCharacterBase override */
	virtual void Dissolve() override;

protected:
	/** AAuraCharacterBase override */
	virtual void InitAbilitySystemComponentActorInfo() override;
	virtual void InitializeDefaultAttributes() const override;
	/* */

	/** Called when the Stunned property is replicated */
	virtual void OnRep_Stunned() override;

	/** Called when the IsBurning property is replicated */
	virtual void OnRep_IsBurning() override;

	/** Called when starting the game. Sets player state properties to the values from the loaded data */
	void LoadProgress() const;

	/** AAuraCharacterBase override */
	virtual void Die(const FVector& DeathImpulse) override;

	// Alternative Dissolve effect caller to account for the player's specific feature of having more than 1 material
	// on its meshes (body and weapon)
	UFUNCTION(BlueprintImplementableEvent)
	void StartDissolveEffect(const TArray<UMaterialInstanceDynamic*>& DissolveMaterials);
	
	/**
	 * Gameplay Effect configured to set the player's primary attributes to the default values. Only relevant when starting a new game 
	 */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes|Primary")
	TSubclassOf<UGameplayEffect> DefaultPrimaryAttributesEffectClass;

	/**
	 * Gameplay Effect configured to set the player's primary secondary to the default values. Only relevant when starting a new game 
	 */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes|Secondary")
	TSubclassOf<UGameplayEffect> DefaultSecondaryAttributesEffectClass;

	/**
	 * Gameplay Effect configured to set the player's vital attributes to the default values. Only relevant when starting a new game 
	 */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes|Vital")
	TSubclassOf<UGameplayEffect> DefaultVitalAttributesEffectClass;

	/** Used in the dissolve effect */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dissolve")
	TArray<UMaterialInstance*> AdditionalDissolveMaterials;

	/** Used in the dissolve effect */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dissolve")
	TArray<UMaterialInstance*> AdditionalDissolveWeaponMaterials;

	/**
	 * Time to wait to be actually destroyed, allowing execution of mechanics regarding player death, such as the dissolve effect
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Death")
	float DeathTime = 5.f;
	
	FTimerHandle DeathTimer;

private:
	/** RPC to play the visual effect when leveling up */
	UFUNCTION(NetMulticast, Reliable)
	void MulticastLevelUpEffect();

	/** Camera's spring arm */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> SpringArm;

	/** The character's camera. For a top-down game, its rotation is locked */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> Camera;

	/** The particle effect to be played when a level up occurs */
	UPROPERTY(VisibleAnywhere, Category = "VisualEffects")
	TObjectPtr<UNiagaraComponent> LevelUpNiagaraComponent;
};
