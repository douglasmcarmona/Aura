// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "ArcaneBladeComponent.generated.h"

class UNiagaraComponent;
class UNiagaraSystem;

/* Broadcasts only the actors filtered for receiving damage (see ProcessOverlaps method) */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyFirstHit, AActor*, HitActor);

/**
 * Custom BoxCollision component created to be used by the arcane blades. Contains a niagara effect which represents a blade
 * and custom overlap event handling
 */
UCLASS(Blueprintable)
class AURA_API UArcaneBladeComponent : public UBoxComponent
{
	GENERATED_BODY()

public:
	UArcaneBladeComponent();

	// ActorComponent override
	virtual void OnComponentCreated() override;

	/* Holds the references of all actors overlapped with the blade at the current processing frame */
	UPROPERTY()
	TArray<AActor*> OverlappedActors;
	
	/* Holds the references of all actors overlapped with the blade at the previous processing frame */
	UPROPERTY()
	TArray<AActor*> PreviousOverlappedActors;

	UPROPERTY(BlueprintAssignable)
	FOnEnemyFirstHit OnEnemyFirstHit;
	
protected:
	/* Manually handles overlap events rather than binding to PrimitiveComponent's delegates. This is done so to prevent
	 * damage spamming because of subsequent overlaps, which happens on successful knockbacks
	 */
	UFUNCTION(BlueprintCallable)
	void ProcessOverlaps();

	/* Represents the dimensions of the collision volume used for overlap calculations */
	UPROPERTY(EditDefaultsOnly, Category="Box")
	FVector BoxSize = FVector(100.0f, 10.0f, 10.0f);

	/* The Niagara asset, that is, the visual representation of a arcane blade in the game */
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<UNiagaraSystem> BladeEffect;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UNiagaraComponent> BladeNiagaraComponent;

	/* Represents the time interval between the overlap calculations. A type of processing throttle, since this value should
	 * be greater than the engine's tick interval
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="ArcaneBlade|Collision")
	float OverlapDeltaTime = .1f;
};
