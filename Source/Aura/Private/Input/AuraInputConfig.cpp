// Gameplay Ability System Course - Aura

#include "Input/AuraInputConfig.h"
#include "Aura/AuraLogChannels.h"

const UInputAction* UAuraInputConfig::FindAbilityInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
	const FAuraInputAction* AuraInputActionFound = AbilityInputActions.FindByPredicate(
		[InputTag](const FAuraInputAction& AuraInputAction)
		{
			return AuraInputAction.InputTag == InputTag;
		}
	);

	if ((!AuraInputActionFound || !AuraInputActionFound->InputAction) && bLogNotFound)
	{
		UE_LOG(LogAura, Error, TEXT("InputAction for tag [%s] not found on AuraInputConfig [%s]"), *InputTag.ToString(), *GetNameSafe(this));
	}

	return AuraInputActionFound->InputAction;
}
