// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/Projectiles/AuraFireblast.h"

#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "Actor/AuraFireball.h"

FString UAuraFireblast::GetDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	FString Description = GetHeaderText(FString::Printf(TEXT("Fire Blast")), Level, AbilitySystemComponent);
	Description += FString::Printf(TEXT(
		"<Default>Launches %d fire balls in all directions, each coming back and exploding upon return, causing</> %s"
		"<Default> to all enemies in blast radius with a chance to burn</>"),
		MaxNumFireballs,
		*GetDamageText(Level, AbilitySystemComponent));
	return Description + GetLevelText(Level);
}

FString UAuraFireblast::GetNextLevelDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	FString Description = GetNextLevelHeaderText(Level, AbilitySystemComponent);
	Description += FString::Printf(TEXT(
		"<Default>Launches %d fire balls in all directions, each coming back and exploding upon return, causing</> %s"
		"<Default> to all enemies in blast radius with a chance to burn</>"),
		MaxNumFireballs,
		*GetDamageText(Level, AbilitySystemComponent));
	return Description;
}

TArray<AAuraFireball*> UAuraFireblast::SpawnFireballs()
{
	TArray<AAuraFireball*> Fireballs;
	const FVector Forward = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	const FVector Location = GetAvatarActorFromActorInfo()->GetActorLocation();
	const TArray<FRotator> Rotators = UAuraAbilitySystemFunctionLibrary::GetEvenlySpacedRotators(Forward, FVector::UpVector, MaxNumFireballs, 360.f);

	for (const FRotator& Rotator : Rotators)
	{
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(Location);
		SpawnTransform.SetRotation(Rotator.Quaternion());
		AAuraFireball* Fireball = GetWorld()->SpawnActorDeferred<AAuraFireball>(
			FireballClass,
			SpawnTransform,
			GetAvatarActorFromActorInfo(),
			CurrentActorInfo->PlayerController->GetPawn(),
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		
		Fireball->DamageParams = MakeDamageEffectParamsFromClassDefaults();
		Fireball->ExplosionDamageParams = MakeDamageEffectParamsFromClassDefaults();
		Fireball->SetOwner(GetAvatarActorFromActorInfo());
		Fireball->FinishSpawning(SpawnTransform);
		Fireballs.Add(Fireball);
	}
	
	return Fireballs;	
}
