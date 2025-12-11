// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/AuraDamageGameplayAbility.h"
#include "AuraProjectileSpell.generated.h"

class AAuraProjectile;
class UGameplayEffect;
struct FGameplayTag;

/**
 * DamageAbility subtype that causes damage via projectile spawning. The projectiles themselves will be responsible for
 * actually carrying over the damage related data
 */

UCLASS()
class AURA_API UAuraProjectileSpell : public UAuraDamageGameplayAbility
{
	GENERATED_BODY()

protected:
	/**
	 * Spawns the projectile. Hands over damage data set on the ability to it
	 * @param ProjectileTargetLocation The target location to be hit by the projectile (the mouse cursor location)
	 * @param SocketTag GameplayTag which identifies a TaggedSocket. The socket represents the location at which the projectile should be spawned
	 * @param bOverridePitch Indicates if the projectile will be spawned with an overriden pitch. This results in an arc motion towards the target     
	 * @param PitchOverride The angle to aim the projectile at. Up or down
	 * @return The spawned projectile
	 */
	UFUNCTION(BlueprintCallable, Category = "Projectile", BlueprintPure=false)
	virtual AAuraProjectile* SpawnProjectile(const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, const bool bOverridePitch = false, const float PitchOverride = 0.f);

	/**
	 * Can be overriden by subclasses to perform additional settings on the projectile before it's spawned. Such settings depend on
	 * spell mechanics
	 * @param  Projectile The projectile to be spawned
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Projectile", BlueprintPure=false)
	void SetAdditionalProjectileValues(AAuraProjectile* Projectile);

	/**
	 * Native version of the SetAdditionProjectileValues function
	 * @param Projectile The projectile to be spawned
	 */
	virtual void SetAdditionalProjectileValues_Implementation(AAuraProjectile* Projectile) {};	
	
	/** The projectile type */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AAuraProjectile> ProjectileClass;
};
