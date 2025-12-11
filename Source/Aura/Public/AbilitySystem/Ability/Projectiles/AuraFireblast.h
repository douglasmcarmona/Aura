// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/AuraDamageGameplayAbility.h"
#include "AuraFireblast.generated.h"

class AAuraFireball;

/**
 * Defines the Fire Blast spell behavior. This spell fires several fireballs in all directions (that is, in a 360 degree arc).
 * Each one of these causes damage when passing through enemies while traveling and is capable of causing additional damage
 * on the way back to the player, for when it reaches a close enough distance, it explodes for an area of effect centered
 * at the impact point. 
 */
UCLASS()
class AURA_API UAuraFireblast : public UAuraDamageGameplayAbility
{
	GENERATED_BODY()

public:
	/** AuraGameplayAbility native override */
	virtual FString GetDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) override;
	/** AuraGameplayAbility native override */
	virtual FString GetNextLevelDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent) override;

	/**
	 * Sets up and spawns the fireballs in all directions. Just like the firebolt spell, the fireballs carry over damage
	 * parameters
	 */
	UFUNCTION(BlueprintCallable)
	TArray<AAuraFireball*> SpawnFireballs();	

protected:
	/** The number of fireballs to be spawned. The greater this number, the more directions the spell can cover */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 MaxNumFireballs = 12;

	/** The type of the spawned fireballs */
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AAuraFireball> FireballClass;
	
};
