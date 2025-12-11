// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SpawnedActorTracker.generated.h"

/* Called to notify the ability that the tracked actor has been destroyed. */
DECLARE_MULTICAST_DELEGATE(FOnSpawnedActorDestroyed);

/**
 * This class represents a utility that is able to keep track of a given actor instance spawned in the world by
 * an AuraGameplayAbility. When needed (which is controlled by a boolean property in that class), an object of this class
 * is instantiated, and then it can be used to access the spawned actor.
 *
 * This functionality makes sense for abilities that spawn actors that live in the world for a considerable amount of seconds,
 * and are considered active during that period of time
 */
UCLASS()
class AURA_API USpawnedActorTracker : public UObject
{
	GENERATED_BODY()

public:
	friend class UAuraGameplayAbility;
	
private:
	/**
	 * Handles the configuration needed to start the tracking functionality
	 * @param Owner The actor that spawned the one that will be tracked
	 * @param ActorClass The class of the spawned actor. Filled in with data set on the ability
	 */
	UFUNCTION(BlueprintCallable)
	void StartTracking(AActor* Owner, UClass* ActorClass);

	/**
	 * (AActor::OnDestroyed callback) Called when the tracked actor has reached its lifespan.
	 * @param DestroyedActor The destroyed actor
	 */
	UFUNCTION()
	void SpawnedActorDestroyed(AActor* DestroyedActor);

	/**
	 * Checks if there's a valid actor being tracked
	 * @return True if the tracked actor is valid. False otherwise
	 */
	UFUNCTION(BlueprintCallable)
	bool IsTracking() const;

	/* The actor being tracked */
	UPROPERTY()
	TWeakObjectPtr<AActor> TrackedActor;

	/* The class of the actor being tracked */
	UPROPERTY()
	TSubclassOf<AActor> TrackedActorClass;

	/* The actor that owns the ability which spawned the tracked actor */
	UPROPERTY()
	TObjectPtr<AActor> AvatarActor;

	FOnSpawnedActorDestroyed OnSpawnedActorDestroyed;
};
