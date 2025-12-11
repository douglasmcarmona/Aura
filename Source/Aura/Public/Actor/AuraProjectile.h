// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AbilitySystem/AuraAbilitySystemTypes.h"
#include "AuraProjectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UNiagaraSystem;

/**
 * Represents a generic projectile spawned by spells that work that way. For those spells, the projectile itself is what
 * carries over the damage GameplayEffect related data and ultimately applies it on targets. It can also impart the knockback
 * force when successful.
 */
UCLASS()
class AURA_API AAuraProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	AAuraProjectile();	
	virtual void Destroyed() override;

	/** Gives the projectile its movement features */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	/** Contains the damage related data needed to apply damage */
	UPROPERTY(BlueprintReadWrite)
	FDamageEffectParams DamageParams;

	/** The projectile will actually work when this component overlaps with other actors */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USphereComponent> Sphere;

	/** Reference to the homing target used to correct trajectory. This is set by the ability that spawned the projectile */
	UPROPERTY()
	TObjectPtr<USceneComponent> HomingTargetSceneComponent;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	/**
	 * Provides visual and sound effects for this projectile
	 */
	UFUNCTION(BlueprintCallable)
	virtual void PlayEffects();

	/** True if this projectile has hit something. False otherwise */
	bool bHit = false;

private:
	/** Visual effect played when the projectile has hit something */
	UPROPERTY(EditAnywhere, Category = "Effects")
	TObjectPtr<UNiagaraSystem> ImpactEffect;

	/** Sound effect played when the projectile has hit something */
	UPROPERTY(EditAnywhere, Category = "Effects")
	TObjectPtr<USoundBase> ImpactSound;
};
