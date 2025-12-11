// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "AuraEffectActor.generated.h"

UENUM(BlueprintType)
enum class EEffectApplicationPolicy : uint8
{
	DoNotApply,
	ApplyOnOverlap,
	ApplyOnEndOverlap
};

UENUM(BlueprintType)
enum class EEffectRemovalPolicy : uint8
{
	RemoveOnEndOverlap,
	DoNotRemove
};

/**
 * Represents an actor capable of applying GameplayEffects to other actors when interacting with them via collision events.
 * Can be used as a base class to actors in the game that may affect characters in different ways (pickups, causing damage, etc.)
 */
UCLASS()
class AURA_API AAuraEffectActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AAuraEffectActor();
	virtual void Tick(float DeltaTime) override;

protected:	
	virtual void BeginPlay() override;

	/**
	 * Handy function to apply a GameplayEffect to an actor
	 * @param TargetActor The actor the effect will be applied to
	 * @param GameplayEffectClass The GameplayEffect configuration
	 */
	UFUNCTION(BlueprintCallable)
	void ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect> GameplayEffectClass);

	/**
	 * Handy function to apply GameplayEffects to an actor at the beginning of overlap events
	 * @param TargetActor The actor the effect will be applied to
	 */
	UFUNCTION(BlueprintCallable)
	void OnOverlap(AActor* TargetActor);

	/**
	 * Handy function to apply GameplayEffects to an actor at the end of an overlap event
	 * @param TargetActor The actor the effect will be applied to 
	 */
	UFUNCTION(BlueprintCallable)
	void OnEndOverlap(AActor* TargetActor);

	/**
	 * Allows this actor to perform a rotating motion
	 */
	UFUNCTION(BlueprintCallable)
	void StartRotation();

	/**
	 * Allow this actor to perform a sinusoidal motion
	 */
	UFUNCTION(BlueprintCallable)
	void StartSinusoidalMovement();

	/** GameplayEffect to be applied instantaneously */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects|Instant")
	TSubclassOf<UGameplayEffect> InstantGameplayEffectClass;

	/** Informs the moment the instant GameplayEffect must be applied at */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects|Instant")
	EEffectApplicationPolicy InstantEffectApplicationPolicy;

	/** GameplayEffect to be applied during a period of time */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects|Duration")
	TSubclassOf<UGameplayEffect> DurationGameplayEffectClass;

	/** Informs the moment the duration GameplayEffect must be applied at */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects|Duration")
	EEffectApplicationPolicy DurationEffectApplicationPolicy;

	/** GameplayEffect to be applied that lasts until removed manually */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects|Infinite")
	TSubclassOf<UGameplayEffect> InfiniteGameplayEffectClass;

	/** Informs the moment the infinite GameplayEffect must be applied at */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects|Infinite")
	EEffectApplicationPolicy InfiniteEffectApplicationPolicy;

	/** Informs the moment the instant GameplayEffect must be removed at */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects|Infinite")
	EEffectRemovalPolicy InfiniteEffectRemovalPolicy;

	/** Indicates if this actor should be destroyed after the GameplayEffect has been applied */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects")
	bool bDestroySelfOnEffectApplication;

	/** Indicates if the GameplayEffect should be applied to enemy characters */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Applied Effects")
	bool bApplyEffectsToEnemies;

	/** The level of this effect actor */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Applied Effects")
	float ActorLevel = 1.f;

	/** True if this actor can perform a rotation motion */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Pickup Movement")
	bool bRotates = false;

	/** Rate of this actor's rotation update */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Pickup Movement")
	float RotationRate = 45.f;

	/** True if this actor can perform a sinusoidal motion */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Pickup Movement")
	bool bSinusoidalMovement = false;

	/** When performing a sinusoidal motion, determines how far the movement should be (high and low apexes) */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Pickup Movement")
	float SineAmplitude;

	/** The greater this number, the faster the actor will perform the sinusoidal motion */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Pickup Movement")
	float SinePeriodConstant = 1.f;

	/** This actor's initial location */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Pickup Movement")
	FVector InitialLocation;

	/** This actor's updated location (sinusoidal motion) */
	UPROPERTY(BlueprintReadWrite)
	FVector CalculatedLocation = FVector::ZeroVector;

	/** This actor's updated rotation (rotating motion) */
	UPROPERTY(BlueprintReadWrite)
	FRotator CalculatedRotation = FRotator::ZeroRotator;

private:
	/**
	 * Calculates the updated location and rotation values to perform the rotating and sinusoidal motions
	 * @param DeltaTime Rate of calculation execution
	 */
	void ActorMovement(const float DeltaTime);

	/** Keeps track of infinite GameplayEffects so that they can be correctly removed afterwards */
	TMap<uint32, FActiveGameplayEffectHandle> ActiveEffectHandlers;
	
	/** The Total amount of time this actor has been active in the game */
	float RunningTime = 0.f;
};
