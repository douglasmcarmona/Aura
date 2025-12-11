// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagContainer.h"
#include "AuraPlayerController.generated.h"

class AMagicCircle;
class UNiagaraSystem;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class IHighlightInterface;
class UAuraInputConfig;
class UAuraAbilitySystemComponent;
class USplineComponent;
class UDamageTextComponent;

/** used mainly for the highlight mechanic */
enum ETargetingStatus
{
	NotTargeting,
	TargetingEnemy,
	TargetingNonEnemy,	
};

/**
 * Custom controller class. For this game, the controller has been configured to enable the following mechanics:
 * 
 * - Auto run: players can move to locations in the world by simply clicking with the left mouse button
 *  (WASD movement is still enabled)
 * - Run with mouse: if the left mouse button is held for a given time above the threshold set, auto run becomes "run with
 *   mouse"; the player character will continue to run to the location of the mouse cursor (as if chasing it) and stops when
 *   the button is released
 * - Toggle auto run/cast spell for LMB: since auto run is configured to the left mouse button, a spell bound to that input
 *   will be activated only when targeting an enemy, unless that behavior is overriden with the SHIFT key, in which it will
 *   then make the LMB cast the assigned spell
 * - Area of effect spells: when using AoE spells, the cursor will turn into a magic circle which indicates that AoE
 */
UCLASS()
class AURA_API AAuraPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AAuraPlayerController();
	virtual void PlayerTick(float DeltaTime) override;

	/**
	 * Creates a widget to show the amount of damage caused to a character. The widget itself is on a widget
	 * component that is attached to the TargetCharacter and then left to hang around the screen 
	 * @param Damage the amount of damage caused 
	 * @param TargetCharacter the character that received damage
	 * @param bIsBlocked if the attack was blocked
	 * @param bIsCritical if the attack was a critical hit
	 */
	UFUNCTION(Client, Reliable)
	void ShowDamageNumber(const float Damage, ACharacter* TargetCharacter, const bool bIsBlocked, const bool bIsCritical);

	/**
	 * For area of effect spells
	 */
	UFUNCTION(BlueprintCallable)
	void ShowMagicCircle();

	/**
	 * Turn off the magic circle and brings up the cursor again
	 */
	UFUNCTION(BlueprintCallable)
	void HideMagicCircle();

	UFUNCTION(BlueprintCallable)
	void SetMagicCircleMaterial(UMaterialInterface* MagicCircleMaterial);	

protected:
	virtual void BeginPlay() override;

	/* PlayerController override */
	virtual void SetupInputComponent() override;

private:
	/**
	 * Callback to the Movement InputAction (WASD)
	 * @param InputActionValue The normalized value related to the keystrokes
	 */
	void Move(const FInputActionValue& InputActionValue);

	/**
	 * Updates the HitResult internal property and handles the highlight mechanic 
	 */
	void CursorTrace();
	
	/**
	 * Handles what happens when a given input is pressed, including specific actions when that input is the LMB
	 * @param InputTag the GameplayTag which identifies the input
	 */
	UFUNCTION()
	void AbilityInputPressed(FGameplayTag InputTag);

	/**
	 * Handles what happens when a given input is released, including specific actions when that input is the LMB 
	 * @param InputTag the GameplayTag which identifies the input
	 */
	UFUNCTION()
	void AbilityInputReleased(FGameplayTag InputTag);

	/**
	 * Handles what happens when a given input is held, including specific actions when that input is the LMB
	 * @param InputTag the GameplayTag which identifies the input
	 */
	UFUNCTION()
	void AbilityInputHeld(FGameplayTag InputTag);

	// The SHIFT key modifies the LMB behavior
	void ShiftPressed() { bShiftKeyDown = true; }
	// The SHIFT key modifies the LMB behavior
	void ShiftReleased() { bShiftKeyDown = false; }

	/**
	 * Handy function to get the player's AbilitySystemComponent
	 * @return player's AbilitySystemComponent, cast in advance to our custom implementation
	 */
	UAuraAbilitySystemComponent* GetAuraASC();

	/**
	 * Handles running with the mouse. Mechanic implemented with splines
	 */
	void AutoRun();

	/**
	 * Handles the magic circle movement with the mouse, when activated
	 */	
	void UpdateMagicCircle();

	/**
	 * Checks if Actor can be highlighted
	 * @param Actor the actor under the cursor	 
	 */
	bool IsValidHighlightActor(const AActor* Actor) const;


	/** Reference to the DataAsset that drives input configuration */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UAuraInputConfig> InputConfigSource;

	/** InputMappingContext, containing input to action mappings*/
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> AuraContext;

	/** InputAction that triggers movement */
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	/** InputAction to change LMB behavior; manually casts spells even when not targetting an enemy */
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> ShiftAction;

	/** Last actor found under the mouse cursor */
	UPROPERTY(VisibleAnywhere, Category = "Interaction")
	TObjectPtr<AActor> LastActor;

	/** Current actor found under the mouse cursor */
	UPROPERTY(VisibleAnywhere, Category = "Interaction")
	TObjectPtr<AActor> ThisActor;

	/** Used to create the component which contains the DamageText widget */
	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	TSubclassOf<UDamageTextComponent> DamageTextComponentClass;

	/** Reference to the AbilitySystemComponent cast in advance to our custom implementation */
	UPROPERTY()
	TObjectPtr<UAuraAbilitySystemComponent> AuraASC;

	/** Struct that contains data regarding the mouse cursor trace. Updated every frame */
	FHitResult CursorHit;

	/** Actual destination of player movement. Might be overriden depending on whether the cursor is on a valid location or not */	 
	FVector CachedDestination = FVector::ZeroVector;

	/** Time elapsed while moving with the mouse button held */
	float FollowTime = 0.f;

	/** Minimum time interval to be surpassed for the input to be considered as held */
	float ShortPressThreshold = 0.5f;

	/** Whether ot not the player is auto running */
	bool bAutoRunning = false;

	/** Whether the player is holding the SHIFT key */
	bool bShiftKeyDown = false;

	/** It's changed according to the actor currently under the cursor */
	ETargetingStatus TargetingStatus = NotTargeting;

	/** Radius of tolerance around the location under the cursor when auto running. Makes movement less restrict */
	UPROPERTY(EditDefaultsOnly)
	float AutoRunAcceptanceRadius = 50.f;

	/** Used to calculate the path which the player will travel on when auto running, accounting for obstacles in the way */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USplineComponent> Spline;

	/** Particle effect shown on the location of the cursor when LMB is clicked */
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UNiagaraSystem> ClickNiagaraSystem;

	/** Used to create the magic circle */
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AMagicCircle> MagicCircleClass;

	/** Instantiated reference of the magic circle. Replaces the default cursor when valid */
	UPROPERTY()
	TObjectPtr<AMagicCircle> MagicCircle;
};
