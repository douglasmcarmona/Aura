// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/AuraDamageGameplayAbility.h"
#include "AuraBeamSpell.generated.h"

/**
 * Ability that casts a beam which can propagate to additional targets, causing damage to all of them 
 */
UCLASS()
class AURA_API UAuraBeamSpell : public UAuraDamageGameplayAbility
{
	GENERATED_BODY()

public:
	/**
	 * Sets the reference variables used to perform the propagation. That reference being the first target hit by the ability
	 * @param HitResult Structure containing data regarding actors hit with the mouse cursor when the ability is activated 
	 */
	UFUNCTION(BlueprintCallable)
	void SetCursorDataInfo(const FHitResult& HitResult);

	/**
	 * Sets the reference properties about the ability user 
	 */
	UFUNCTION(BlueprintCallable)
	void SetOwnerInfo();

	/**
	 * Performs a trace to hit a target with the beam. It's made by sphere trace to give a small tolerance area around the cursor,
	 * so that the player doesn't need to be too precise when targeting enemies
	 * @param BeamTargetLocation The location which the mouse cursor was at when the ability was activated
	 */
	UFUNCTION(BlueprintCallable)
	void TraceFirstTarget(const FVector& BeamTargetLocation);

	/**
	 * Gets more targets to hit with the beam. A target is a valid additional target when it's located around the first
	 * beam target within a given radius 
	 * @param OutAdditionalTargets The array of additional targets to be hit by the beam
	 */
	UFUNCTION(BlueprintPure)
	void GetAdditionalTargets(TArray<AActor*>& OutAdditionalTargets);

	/**
	 * Tell blueprints to handle logic when the first target hit by the beam dies
	 * @param DeadActor The target that was killed by the beam
	 */
	UFUNCTION(BlueprintImplementableEvent)
	void OnPrimaryTargetDeath(AActor* DeadActor);

	/**
	 * Tell blueprints to handle logic when an additional target hit by the beam dies
	 * @param DeadActor The target that was killed by the beam
	 */
	UFUNCTION(BlueprintImplementableEvent)
	void OnAdditionalTargetDeath(AActor* DeadActor);
	
protected:
	/** Stores the location the mouse cursor was at when the beam was activated */
	UPROPERTY(BlueprintReadWrite, Category="Beam")
	FVector CursorHitLocation;

	/** Stores the actor at the cursor's location at the moment the beam was activated */
	UPROPERTY(BlueprintReadWrite, Category="Beam")
	TObjectPtr<AActor> CursorHitActor;

	/** Handy property to store the PlayerController. Used mainly to control the cursor's visibility (should be hidden
	  while the beam is active) */
	UPROPERTY(BlueprintReadWrite, Category="Beam")
	TObjectPtr<APlayerController> OwnerPlayerController;

	/** Handy property to store the player character. Used as the beam's origin point */
	UPROPERTY(BlueprintReadWrite, Category="Beam")
	TObjectPtr<ACharacter> OwnerCharacter;

	/** The maximum number of targets the beam can hit */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Beam")
	int32 MaxNumTargets = 5;

	/** Additional targets must be up to this distance far from the previous target hit to be a valid target */
	UPROPERTY(EditDefaultsOnly, Category="Beam")
	float MaxPropagationDistance = 500.f;	
};
