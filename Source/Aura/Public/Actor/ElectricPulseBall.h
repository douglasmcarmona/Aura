// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AuraProjectile.h"
#include "ElectricPulseBall.generated.h"

class UNiagaraComponent;

/**
 * Notifies the ability that the ball has its lifespan expired
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnElectricPulseBallDestroyed);

UCLASS()
class AURA_API AElectricPulseBall : public AAuraProjectile
{
	GENERATED_BODY()

public:
	AElectricPulseBall();
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	/**
	 * Handy function to set the Electric Ball's MaxEffectDistance property. Called from the ability
	 * @param InMaxEffectDistance MaxEffectDistance input 
	 */
	void SetMaxEffectDistance(const float InMaxEffectDistance);

	/**
	 * Handy function to set the Electric Ball's DamageDeltaTime property. Called from the ability
	 * @param InDamageDeltaTime DamageDeltaTime input 
	 */
	void SetDamageDeltaTime(const float InDamageDeltaTime);

	/**
	 * (Server RPC) Puts the Electric Ball into motion. Called every time the ability input is processed
	 */
	UFUNCTION(Server, Reliable)
	void ServerStartMovement();

	/**
	 * (Server RPC) Stops the electric ball movement. Called when the distance threshold between the target location
	 * is reached
	 */
	UFUNCTION(Server, Reliable)
	void ServerStopMovement();

	/**
	 * Starts the timer which executes the damage dealing routine every DamageDeltaTime seconds (see DamageDeltaTime property)
	 */	
	void StartCauseDamage();

	/**
	 * This is where the electric ball causes damage to targets. That means applying the Damage GameplayEffect and executing
	 * the corresponding GameplayCues
	 */
	void CauseDamage();

	/**
	 * (NetMulticast RPC) Plays the visual and sound effects of the Electric Pulses. It's done outside the CauseDamage function to enable the
	 * sending of one single RPC, which will then run a GameplayCue locally for each target 
	 * @param PulseTargets The array of targets that suffered damage at the time
	 */
	UFUNCTION(NetMulticast, Unreliable)
	void MulticastSpawnElectricPulses(const TArray<AActor*>& PulseTargets);

	/**
	 * Updates the reference to the dummy actor that holds the location of the cursor when the input is pressed, which translates
	 * to the new destination of the Electric Ball.
	 * @param HomingTarget The dummy target spawned at the location of the cursor
	 */
	UFUNCTION(BlueprintCallable)
	void UpdateHomingTarget(AActor* HomingTarget);	
	
	virtual void Destroyed() override;

	UPROPERTY(BlueprintAssignable)
	FOnElectricPulseBallDestroyed OnElectricPulseBallDestroyed;

protected:
	virtual void BeginPlay() override;	

	// AuraProjectile override
	virtual void PlayEffects() override;

	/** The visual representation of the Electric Pulse Ball actor */
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UNiagaraComponent> ElectricBallNiagaraComponent;

	/** The fade effect to be played when the ball expires */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Effects")
	TObjectPtr<UNiagaraSystem> DestroyedVFX;

	/** The sound the ball makes while it's active */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Effects")
	TObjectPtr<USoundBase> LoopingSoundAsset;

private:
	/**
	 * Handy function to determine the ball's new direction after the dummy target changes
	 * @return The updated direction the ball will move at 
	 */
	FVector GetDirectionToHomingTarget() const;

	/**
	 * Updates our custom Velocity property. Enables clients to have access to the updated value to be set in the
	 * ProjectileMovementComponent
	 * @param InVelocity The new velocity vector representing the ball's movement
	 */
	void SetVelocity(const FVector& InVelocity);

	/**
	 * Updates our custom IsHomingProjectile property. Enables clients to have access to the updated value to be set in the
	 * ProjectileMovementComponent
	 * @param InIsHomingProjectile Whether the ball will move towards the dummy destination actor
	 */
	void SetIsHomingProjectile(const bool InIsHomingProjectile);
	
	/**
	 * Called when the dummy actor at the destination point is replicated
	 */
	UFUNCTION()
	void OnRep_EndLocationActor() const;
	
	/**
	 * Called when the Velocity property is replicated to clients
	 */
	UFUNCTION()
	void OnRep_Velocity() const;

	/**
	 * Called when the IsHomingProjectile property is replicated to clients
	 */
	UFUNCTION()
	void OnRep_IsHomingProjectile() const;

	/** Set by AuraElectricPulseBallSpell class */
	float MaxEffectDistance = 0.f;

	/** Set by AuraElectricPulseBallSpell class */
	float DamageDeltaTime = 0.f;	

	/** Our custom Velocity property to be set in the ProjectileMovementComponent. Since the component's property doesn't
	 * replicate, we need this to update the ball's movement consistently between all clients */
	UPROPERTY(ReplicatedUsing=OnRep_Velocity)
	FVector Velocity;

	/** Our custom IsHomingProjectile property to be set in the ProjectileMovementComponent. Since the component's property doesn't
	 * replicate, we need this to update the ball's movement consistently between all clients*/
	UPROPERTY(ReplicatedUsing=OnRep_IsHomingProjectile)
	bool bIsHomingProjectile;

	/** Reference to the dummy actor spawned at the updated destination point. This is done for the ProjectileMovementComponent
	 * must have a SceneComponent set as the HomingTargetComponent
	 */
	UPROPERTY(ReplicatedUsing=OnRep_EndLocationActor)
	TObjectPtr<AActor> EndLocationActor;

	/** The sound the ball makes while it's active */
	UPROPERTY()
	TObjectPtr<UAudioComponent> LoopingSound;

	/** The timer that controls the damage dealing cycle */
	FTimerHandle DamageTimerHandle;
};
