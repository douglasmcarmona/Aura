// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "DamageTextComponent.generated.h"

/**
 * Responsible for showing the floating text above a character's head that says the damage taken
 */
UCLASS()
class AURA_API UDamageTextComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	/**
	 * Sends data to blueprints regarding the damage the character received
	 * @param Damage The amount of damage received
	 * @param bIsBlocked True, if the damage caused is from a blocked hit. False otherwise
	 * @param bIsCritical True, if the damage caused is from a critical hit. False otherwise
	 */
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetDamageText(float Damage, bool bIsBlocked, bool bIsCritical);
};
