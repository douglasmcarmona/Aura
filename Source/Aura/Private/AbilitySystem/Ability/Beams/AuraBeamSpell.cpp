// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/Beams/AuraBeamSpell.h"

#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "GameFramework/Character.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/KismetSystemLibrary.h"

void UAuraBeamSpell::SetCursorDataInfo(const FHitResult& HitResult)
{
	if (HitResult.bBlockingHit)
	{
		CursorHitLocation = HitResult.ImpactPoint;
		CursorHitActor = HitResult.GetActor();
	}
	else
	{
		CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true);
	}
}

void UAuraBeamSpell::SetOwnerInfo()
{
	if (CurrentActorInfo)
	{
		OwnerPlayerController = CurrentActorInfo->PlayerController.Get();
		OwnerCharacter = Cast<ACharacter>(CurrentActorInfo->AvatarActor);
	}
}

void UAuraBeamSpell::TraceFirstTarget(const FVector& BeamTargetLocation)
{
	check(OwnerCharacter);
	if (!OwnerCharacter->Implements<UCombatInterface>()) return;

	const USkeletalMeshComponent* Weapon = ICombatInterface::Execute_GetWeapon(OwnerCharacter);
	if (!Weapon) return;

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(OwnerCharacter);
	FHitResult HitResult;
	UKismetSystemLibrary::SphereTraceSingle(
		OwnerCharacter,
		Weapon->GetSocketLocation(FName("TipSocket")),
		BeamTargetLocation,
		10.f,
		TraceTypeQuery1,
		false,
		ActorsToIgnore,
		EDrawDebugTrace::None,
		HitResult,
		true
		);
	
	if (HitResult.bBlockingHit)
	{
		CursorHitLocation = HitResult.ImpactPoint;
		CursorHitActor = HitResult.GetActor();
	}
	ICombatInterface* FirstTargetCI = Cast<ICombatInterface>(CursorHitActor);
	if (!FirstTargetCI) return;
	
	if (FirstTargetCI->GetOnDeathDelegate().IsAlreadyBound(this, &UAuraBeamSpell::OnAdditionalTargetDeath))
	{
		FirstTargetCI->GetOnDeathDelegate().RemoveDynamic(this, &UAuraBeamSpell::OnAdditionalTargetDeath);		
	}
	if (!FirstTargetCI->GetOnDeathDelegate().IsAlreadyBound(this, &UAuraBeamSpell::OnPrimaryTargetDeath))
	{
		FirstTargetCI->GetOnDeathDelegate().AddDynamic(this, &UAuraBeamSpell::OnPrimaryTargetDeath);		
	}
}

void UAuraBeamSpell::GetAdditionalTargets(TArray<AActor*>& OutAdditionalTargets)
{
	TArray<AActor*> OverlappingActors;
	const int32 EffectiveAdditionalTargetCount = FMath::Min(MaxNumTargets-1, GetAbilityLevel()-1);	
	// const int32 EffectiveAdditionalTargetCount = 4;	
	if (EffectiveAdditionalTargetCount <= 0) return;
	
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(OwnerCharacter);
	ActorsToIgnore.Add(CursorHitActor);

	UAuraAbilitySystemFunctionLibrary::GetAllLivePlayersWithinRadius(
		GetAvatarActorFromActorInfo(),
		OverlappingActors,
		ActorsToIgnore,
		850.f,
		CursorHitActor->GetActorLocation(),
		false
		);

	OverlappingActors.RemoveAll([this](const AActor* Actor)
	{
		return !UAuraAbilitySystemFunctionLibrary::AreNotFriends(Actor, OwnerCharacter);	
	});

	for (AActor* Actor : OverlappingActors)
	{
		ICombatInterface* AdditionalTargetCI = Cast<ICombatInterface>(Actor);
		if (!AdditionalTargetCI) continue;
		
		if (AdditionalTargetCI->GetOnDeathDelegate().IsAlreadyBound(this, &UAuraBeamSpell::OnPrimaryTargetDeath))
		{
			AdditionalTargetCI->GetOnDeathDelegate().RemoveDynamic(this, &UAuraBeamSpell::OnPrimaryTargetDeath);
		}
		if (!AdditionalTargetCI->GetOnDeathDelegate().IsAlreadyBound(this, &UAuraBeamSpell::OnAdditionalTargetDeath))
		{
			AdditionalTargetCI->GetOnDeathDelegate().AddDynamic(this, &UAuraBeamSpell::OnAdditionalTargetDeath);			
		}
	}
	
	UAuraAbilitySystemFunctionLibrary::GetClosestTargets(EffectiveAdditionalTargetCount, CursorHitLocation, OverlappingActors, OutAdditionalTargets, MaxPropagationDistance);
}

