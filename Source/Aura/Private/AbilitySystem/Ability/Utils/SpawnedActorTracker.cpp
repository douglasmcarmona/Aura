// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/Utils/SpawnedActorTracker.h"

#include "Kismet/GameplayStatics.h"

void USpawnedActorTracker::StartTracking(AActor* Owner, UClass* ActorClass)
{
	TrackedActorClass = ActorClass;
	AvatarActor = Owner;
	TArray<AActor*> SpawnedActors;
	UGameplayStatics::GetAllActorsOfClass(Owner, TrackedActorClass, SpawnedActors);

	for (AActor* Actor : SpawnedActors)
	{
		if (Actor->GetOwner() == AvatarActor)
		{
			TrackedActor = Actor;
			if (!TrackedActor->OnDestroyed.IsAlreadyBound(this, &USpawnedActorTracker::SpawnedActorDestroyed))
			{
				TrackedActor->OnDestroyed.AddDynamic(this, &USpawnedActorTracker::SpawnedActorDestroyed);
			}			
			break;
		}
	}
}

void USpawnedActorTracker::SpawnedActorDestroyed(AActor* DestroyedActor)
{
	TrackedActor = nullptr;
	AvatarActor = nullptr;
	OnSpawnedActorDestroyed.Broadcast();
}

bool USpawnedActorTracker::IsTracking() const
{
	return TrackedActor != nullptr && AvatarActor != nullptr;
}
