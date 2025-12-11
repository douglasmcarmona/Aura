// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PointCollection.generated.h"

#define SETUP_POINT(PointNumber) \
	Point_##PointNumber = CreateDefaultSubobject<USceneComponent>("Point" #PointNumber); \
	Point_##PointNumber->SetupAttachment(GetRootComponent()); \
	ImmutablePoints.Add(Point_##PointNumber);

/**
 * Represents a collection of points in world space. They are used as spawning locations for the objects an ability spawns,
 * which actually cause damage to targets. This collection is used rather than fully calculated points to simplify the additional
 * calculation made to get the effective location for a given point, in case that point is not located at ground level when
 * the ability fires off
 */
UCLASS()
class AURA_API APointCollection : public AActor
{
	GENERATED_BODY()
	
public:
	APointCollection();

	/**
	 * Corrects point locations so that they can properly be at ground level. Basically updates the Z component for each
	 * point location
	 * @param NumPoints The actual number of points to be processed 
	 * @param MaxDistance The longest distance a point can be away from this collection's center (RootComponent)
	 * @param YawOverride Angle (in degrees) of an additional rotation performed on a point. Offers variation with each execution
	 * @return An NumPoints length array containing the points with their updated locations 
	 */
	UFUNCTION(BlueprintPure)
	TArray<USceneComponent*> GetGroundPoints(const int32 NumPoints, const float MaxDistance = -1, const float YawOverride = 0.f) const;

private:
	/** Our base point collection. Useful for iteration */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TArray<USceneComponent*> ImmutablePoints;

	/** The first point in our collection. It's set up as the root */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_0;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_1;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_2;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_3;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_4;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_5;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_6;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_7;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_8;

	/** Additional point in the collection */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> Point_9;
};
