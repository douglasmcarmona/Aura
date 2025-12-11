// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "AuraInputConfig.h"
#include "AuraInputComponent.generated.h"

/**
 * Custom input component. Designed to allow each input to activate any ability so that the player can have full control
 * of their spell bar.
 *
 * The input actions are bound to generic callback functions, which, in turn, are able to receive a GameplayTag parameter
 * (the input tag). This allows the PlayerController itself to define functions that have a GameplayTag parameter, since
 * those tags are used to know what abilities should be activated.
 */
UCLASS()
class AURA_API UAuraInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	/**
	 * Binds the PlayerController functions to input actions set on the InputConfig Data Asset 
	 * @tparam UserClass Functions' owner class (PlayerController)
	 * @tparam PressedFuncType Signature of the function to be executed when an input is pressed (void (FGameplayTag))  
	 * @tparam ReleasedFuncType Signature of the function to be executed when an input is released (void (FGameplayTag))
	 * @tparam HeldFuncType Signature of the function to be executed when an input is held (void (FGameplayTag))
	 * @param InputConfig The data asset which contains the array of InputActions with their GameplayTags
	 * @param Object Owner of the callback functions (PlayerController object)
	 * @param PressedFunc Function to be executed when an input is pressed
	 * @param ReleasedFunc Function to be executed when an input is released
	 * @param HeldFunc Function to be executed when an input is held
	 */
	template<class UserClass, typename PressedFuncType, typename ReleasedFuncType, typename HeldFuncType>
	void BindAbilityActions(UAuraInputConfig* InputConfig, UserClass* Object, PressedFuncType PressedFunc, ReleasedFuncType ReleasedFunc, HeldFuncType HeldFunc);
};

template<class UserClass, typename PressedFuncType, typename ReleasedFuncType, typename HeldFuncType>
void UAuraInputComponent::BindAbilityActions(UAuraInputConfig* InputConfig, UserClass* Object, PressedFuncType PressedFunc, ReleasedFuncType ReleasedFunc, HeldFuncType HeldFunc)
{
	check(InputConfig);

	for (const FAuraInputAction& InputActionConfig : InputConfig->AbilityInputActions)
	{
		if (InputActionConfig.InputAction && InputActionConfig.InputTag.IsValid())
		{
			if (PressedFunc)
			{				
				BindAction(InputActionConfig.InputAction, ETriggerEvent::Started, Object, PressedFunc, InputActionConfig.InputTag);
			}
			if (ReleasedFunc)
			{
				BindAction(InputActionConfig.InputAction, ETriggerEvent::Completed, Object, ReleasedFunc, InputActionConfig.InputTag);
			}
			if (HeldFunc)
			{
				BindAction(InputActionConfig.InputAction, ETriggerEvent::Triggered, Object, HeldFunc, InputActionConfig.InputTag);
			}
		}		
	}
}
