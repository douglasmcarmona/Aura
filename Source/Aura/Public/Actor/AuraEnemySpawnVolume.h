// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/SaveInterface.h"
#include "AuraEnemySpawnVolume.generated.h"

class AAuraEnemySpawnPoint;
class UBoxComponent;

/**
 * Triggers the spawn enemies mechanic when the player overlaps with it for every enemy spawning point this volume contains 
 */
UCLASS()
class AURA_API AAuraEnemySpawnVolume : public AActor, public ISaveInterface
{
	GENERATED_BODY()
	
public:	
	AAuraEnemySpawnVolume();
	/** SaveInterface override */
	virtual void LoadActor_Implementation() override;

	/** Indicates if this volume has already performed its spawning logic. Used to keep the volume's state upon game 
	* saving/loading */
	UPROPERTY(BlueprintReadOnly, SaveGame)
	bool bReached = false;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	/** Contains all spawning points this volume activates when overlapped */
	UPROPERTY(EditAnywhere)
	TArray<AAuraEnemySpawnPoint*> SpawnPoints;
	
private:
	/** The actual volume which generates overlap events */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UBoxComponent> Box;

};
