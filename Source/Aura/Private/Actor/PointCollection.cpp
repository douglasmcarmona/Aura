// Gameplay Ability System Course - Aura

#include "Actor/PointCollection.h"

#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

APointCollection::APointCollection()
{ 	
	PrimaryActorTick.bCanEverTick = false;

	Point_0 = CreateDefaultSubobject<USceneComponent>("Point_0");
	ImmutablePoints.Add(Point_0);
	SetRootComponent(Point_0);

	SETUP_POINT(1);
	SETUP_POINT(2);
	SETUP_POINT(3);
	SETUP_POINT(4);
	SETUP_POINT(5);
	SETUP_POINT(6);
	SETUP_POINT(7);
	SETUP_POINT(8);
	SETUP_POINT(9);
}

TArray<USceneComponent*> APointCollection::GetGroundPoints(const int32 NumPoints, const float MaxDistance,
	const float YawOverride) const
{	
	checkf(ImmutablePoints.Num() >= NumPoints, TEXT("Attempted to access ImmutablePts out of bounds."));
	TArray<USceneComponent*> ArrayCopy;

	for (USceneComponent* Point : ImmutablePoints)
	{
		if (ArrayCopy.Num() >= NumPoints) return ArrayCopy;
		if (Point != Point_0)
		{
			FVector ToCenter = Point->GetComponentLocation() - GetRootComponent()->GetComponentLocation();
			ToCenter = ToCenter.RotateAngleAxis(YawOverride, FVector::UpVector);
			ToCenter = MaxDistance > 0 && ToCenter.Length() > MaxDistance ? ToCenter.GetSafeNormal() * MaxDistance : ToCenter;
			Point->SetWorldLocation(Point_0->GetComponentLocation() + ToCenter);
		}

		const FVector RaisedLocation = FVector(Point->GetComponentLocation().X, Point->GetComponentLocation().Y, Point->GetComponentLocation().Z + 500.f);
		const FVector LoweredLocation = FVector(Point->GetComponentLocation().X, Point->GetComponentLocation().Y, Point->GetComponentLocation().Z - 500.f);
		FHitResult HitResult;
		TArray<AActor*> IgnoredActors;

		// We don't want characters in the way of the trace done to correct the point's location    
		UAuraAbilitySystemFunctionLibrary::GetAllLivePlayersWithinRadius(
			this,
			IgnoredActors,
			TArray<AActor*>(),
			1500.f,
			GetRootComponent()->GetComponentLocation());

		FCollisionQueryParams CollisionParams;
		CollisionParams.AddIgnoredActors(IgnoredActors);
		GetWorld()->LineTraceSingleByProfile(HitResult, RaisedLocation, LoweredLocation, FName("BlockAll"), CollisionParams);

		const FVector AdjustedLocation = FVector(Point->GetComponentLocation().X, Point->GetComponentLocation().Y, HitResult.ImpactPoint.Z);
		Point->SetWorldLocation(AdjustedLocation);
		Point->SetWorldRotation(UKismetMathLibrary::MakeRotFromZ(HitResult.ImpactNormal));
		ArrayCopy.Add(Point);
	}
	
	return ArrayCopy;
}
