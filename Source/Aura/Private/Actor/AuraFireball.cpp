// Gameplay Ability System Course - Aura


#include "Actor/AuraFireball.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AuraGameplayTags.h"
#include "GameplayCueManager.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"


void AAuraFireball::BeginPlay()
{
	Super::BeginPlay();
}

void AAuraFireball::PlayEffects()
{
	if (GetOwner())
	{
		FGameplayCueParameters CueParams;
		CueParams.Location = GetActorLocation();
		UGameplayCueManager::ExecuteGameplayCue_NonReplicated(GetOwner(), FAuraGameplayTags::Get().GameplayCues_Fireblast, CueParams);
	}
	bHit = true;
}

void AAuraFireball::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == GetInstigator()) return;

	if (!UAuraAbilitySystemFunctionLibrary::AreNotFriends(GetInstigator(), OtherActor)) return;

	if (!HasAuthority()) return;
	
	if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor))
	{
		DamageParams.DeathImpulse = GetActorForwardVector() * DamageParams.DeathImpulseMagnitude;
		DamageParams.TargetAbilitySystemComponent = TargetASC;		
		UAuraAbilitySystemFunctionLibrary::ApplyDamageEffect(DamageParams);
	}		
}

