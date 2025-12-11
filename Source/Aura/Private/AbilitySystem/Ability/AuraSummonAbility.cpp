// Gameplay Ability System Course - Aura


#include "AbilitySystem/Ability/AuraSummonAbility.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"

TArray<FVector> UAuraSummonAbility::GetSpawnLocations()
{
	GetSummonSettings();
	TArray<FVector> SpawnLocations = TArray<FVector>();
	const FVector Forward = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	const FVector Location = GetAvatarActorFromActorInfo()->GetActorLocation();
	const FVector LeftSpreadEdge = Forward.RotateAngleAxis(-SpawnSpreadAngle / 2, FVector::UpVector);
	const float DeltaSpread = SpawnSpreadAngle / MinionCount;	

	for (int32 i = 0; i < MinionCount; i++)
	{
		const FVector Direction = LeftSpreadEdge.RotateAngleAxis(DeltaSpread * i, FVector::UpVector);
		FVector ChosenSpawnLocation = Location + Direction * FMath::FRandRange(MinSpawnDistance, MaxSpawnDistance);

		FHitResult Hit;
		GetWorld()->LineTraceSingleByChannel(Hit, ChosenSpawnLocation + FVector(0.f, 0.f, 1000.f), ChosenSpawnLocation - FVector(0.f, 0.f, 1000.f), ECC_Visibility);
		if (Hit.bBlockingHit)
		{
			ChosenSpawnLocation = Hit.ImpactPoint;
		}
		SpawnLocations.Add(ChosenSpawnLocation);
	}

	return SpawnLocations;
}

void UAuraSummonAbility::GetSummonSettings()
{
	UCurveTable* SummonSettings = UAuraAbilitySystemFunctionLibrary::GetCharacterRoleInfo(GetAvatarActorFromActorInfo())->SummonMinionsAbilitySettings;

	if (!SummonSettings) return;

	const FRealCurve* MaxMinionCountCurve = SummonSettings->FindCurve(FName("MaxMinionCount"), FString());
	const FRealCurve* SpawnSpreadAngleCurve = SummonSettings->FindCurve(FName("SpawnSpreadAngle"), FString());

	if (GetAvatarActorFromActorInfo()->Implements<UCombatInterface>() && MaxMinionCountCurve && SpawnSpreadAngleCurve)
	{
		const int32 AvatarLevel = ICombatInterface::Execute_GetCharacterLevel(GetAvatarActorFromActorInfo());
		MaxMinionCount = MaxMinionCountCurve->Eval(AvatarLevel);
		SpawnSpreadAngle = SpawnSpreadAngleCurve->Eval(AvatarLevel);
		MinionCount = MaxMinionCount - -ICombatInterface::Execute_GetMinionCount(GetAvatarActorFromActorInfo());
	}
}
