// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/Projectiles/AuraElectricPulseBallSpell.h"
#include "Actor/ElectricPulseBall.h"
#include "GameFramework/ProjectileMovementComponent.h"

FString UAuraElectricPulseBallSpell::GetDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	FString Description = GetHeaderText(FString::Printf(TEXT("Electric Pulse Ball")), Level, AbilitySystemComponent);
	Description += FString::Printf(TEXT(
		"<Default>Casts a ball of lightning that moves towards the desired location, dealing</> %s <Default>to all enemies within "
		"a radius every %s with a chance to stun. Its target location can be changed at will during its lifespan of %.0f seconds</>"),
		*GetDamageText(Level, AbilitySystemComponent),
		*GetDamageDeltaTimeText(),
		GetProjectileLifeSpan(Level)
		);
	return Description + GetLevelText(Level);
}

FString UAuraElectricPulseBallSpell::GetNextLevelDescription_Implementation(const int32 Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	FString Description = GetNextLevelHeaderText(Level, AbilitySystemComponent);
	Description += FString::Printf(TEXT(
		"<Default>Casts a ball of lightning that moves towards the desired location, dealing</> %s <Default>to all enemies within "
		"a radius every %s with a chance to stun. Its target location can be changed at will during its lifespan of %.0f seconds</>"),
		*GetDamageText(Level, AbilitySystemComponent),		
		*GetDamageDeltaTimeText(),
		GetProjectileLifeSpan(Level)
		);
	return Description;
}

FString UAuraElectricPulseBallSpell::GetDamageDeltaTimeText() const
{
	return DamageDeltaTime >= 2.f ?
		FString::Printf(TEXT("%.0f seconds"), DamageDeltaTime) :
		FString::Printf(TEXT("%.0f second"), DamageDeltaTime);		
}

void UAuraElectricPulseBallSpell::SetAdditionalProjectileValues_Implementation(AAuraProjectile* Projectile)
{	
	if (AElectricPulseBall* PulseBall = Cast<AElectricPulseBall>(Projectile))
	{				
		PulseBall->SetMaxEffectDistance(MaxEffectDistance);
		PulseBall->SetLifeSpan(GetProjectileLifeSpan(GetAbilityLevel()));		
		PulseBall->SetDamageDeltaTime(DamageDeltaTime);
		PulseBall->ProjectileMovement->InitialSpeed = ProjectileSpeed;
		PulseBall->ProjectileMovement->MaxSpeed = ProjectileSpeed;
		PulseBall->SetOwner(GetAvatarActorFromActorInfo());
	}
}
