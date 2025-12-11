// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Actor/AuraProjectile.h"
#include "AuraFireball.generated.h"

/**
 * A modified projectile that has its homing capabilities removed. The native implementation was simplified so that blueprints
 * can define the projectile's behavior, be that its movement mainly.
 *
 * This projectile was at first designed to be spawned by the Fire Blast spell
 */
UCLASS()
class AURA_API AAuraFireball : public AAuraProjectile
{
	GENERATED_BODY()

public:
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;

	/** Contains the data used to set up the secondary damage applying effect: Explosion */
	UPROPERTY(BlueprintReadWrite)
	FDamageEffectParams ExplosionDamageParams;
	
protected:
	virtual void BeginPlay() override;

	/** AuraProjectile override */
	virtual void PlayEffects() override;
	
};
