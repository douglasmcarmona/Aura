// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AuraProjectileSpell.h"
#include "AuraElectricPulseBallSpell.generated.h"

class AElectricPulseBall;

/**
 * Defines the Electric Pulse Ball spell behavior. This spell fires a ball of lightning that deals damage to all enemies
 * within its area of effect radius. While the ball is active, subsequent inputs will drive the ball's movement in which
 * it'll move towards the location of the cursor.
 */
UCLASS()
class AURA_API UAuraElectricPulseBallSpell : public UAuraProjectileSpell
{
	GENERATED_BODY()

public:
	// AuraGameplayAbilty override
	virtual FString GetDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) override;
	// AuraGameplayAbilty override
	virtual FString GetNextLevelDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) override;
	
protected:
	/**
	 * Handy function to determine the lifespan of the Electric Ball.
	 * @param Level The level of the ability
	 * @return The Electric Ball's lifespan.
	 */
	FORCEINLINE float GetProjectileLifeSpan(const int32 Level) const { return ProjectileLifeSpanBase * Level + ProjectileLifeSpanBase; }

	/**
	 * Handy function to get the description text section that says the frequency at which the Electric Ball will cause damage to enemies
	 * @return A formatted string to be included in the description text with damage delta time information 
	 */
	FString GetDamageDeltaTimeText() const;

	// AuraProjectileSpell override
	virtual void SetAdditionalProjectileValues_Implementation(AAuraProjectile* Projectile) override;

	/** Enemies up to this distance away from the Electric Ball will receive damage */
	UPROPERTY(EditDefaultsOnly, Category = "ElectricPulseBall|Damage")
	float MaxEffectDistance = 500.f;

	/** How often the Electric Ball will try to cause damage to enemies */
	UPROPERTY(EditDefaultsOnly, Category = "ElectricPulseBall|Damage")
	float DamageDeltaTime = 2.f;

	/** The base value used to determine the effective lifespan of the Electric Ball according to the formula:
	 * - LS = PLSB * L + PLSB
	 * Where:
	 * - LS = LifeSpan
	 * - PLSB = ProjectileLifeSpanBase
	 * - L = Ability level
	 */
	UPROPERTY(EditDefaultsOnly, Category = "ElectricPulseBall")
	float ProjectileLifeSpanBase = 5.f;

	/** The speed at which the projectile will move */
	UPROPERTY(EditDefaultsOnly, Category = "ElectricPulseBall")
	float ProjectileSpeed = 250.f;
};
