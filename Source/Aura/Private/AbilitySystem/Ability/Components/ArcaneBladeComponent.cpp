// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/Components/ArcaneBladeComponent.h"
#include "NiagaraComponent.h"

UArcaneBladeComponent::UArcaneBladeComponent()
{
	BladeNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("BladeComponent");	
	
	BoxExtent = BoxSize;
	bHiddenInGame = true;	
	SetGenerateOverlapEvents(false);
}

void UArcaneBladeComponent::OnComponentCreated()
{
	Super::OnComponentCreated();
	BladeNiagaraComponent->SetupAttachment(this);
}

void UArcaneBladeComponent::ProcessOverlaps()
{
	TArray<FOverlapResult> Overlaps;	
	FCollisionQueryParams QueryParams;
	PreviousOverlappedActors.Empty();
	for (AActor* OverlappedActor : OverlappedActors)
	{
		PreviousOverlappedActors.AddUnique(OverlappedActor);
	}
	
	GetWorld()->OverlapMultiByChannel(
		Overlaps,
		GetComponentLocation(),
		FQuat::Identity,
		ECollisionChannel::ECC_Pawn,
		GetCollisionShape());

	OverlappedActors.Empty();
	for (const FOverlapResult& OverlapResult : Overlaps)
	{
		OverlappedActors.AddUnique(OverlapResult.GetActor());
	}
	
	for (AActor* OverlappedActor : OverlappedActors)
	{
		// we should only damage enemies that were not damaged in the previous execution frame
		if (!PreviousOverlappedActors.Contains(OverlappedActor))
		{
			OnEnemyFirstHit.Broadcast(OverlappedActor);			
		}
	}
}
