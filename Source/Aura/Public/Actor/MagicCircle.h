// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MagicCircle.generated.h"

/**
 * Represents the magic circle, which gives the player an indication on an ability's area of effect (AoE) when activated.
 * The circle replaces the default mouse cursor and is destroyed when the ability receives the second input to actually
 * trigger its action.
 */
UCLASS()
class AURA_API AMagicCircle : public AActor
{
	GENERATED_BODY()
	
public:
	AMagicCircle();
	virtual void Tick(float DeltaTime) override;

	/**
	 * MagicCircle getter
	 * @return The magic circle decal property
	 */
	UFUNCTION(BlueprintPure)
	UDecalComponent* GetMagicCircleDecal() const { return MagicCircleDecal; }

	UFUNCTION(BlueprintCallable)
	void SetDecalMaterial(UMaterialInterface* InDecalMaterialInterface);

	/**
	 * AbilityLevel setter
	 * @param InAbilityLevel The ability's level
	 */
	void SetAbilityLevel(const int32 InAbilityLevel);

protected:
	virtual void BeginPlay() override;

	/** Represents the actual magic circle image rendered on surfaces while the circle is active */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MagicCircle")
	TObjectPtr<UDecalComponent> MagicCircleDecal;

	/** The level of an AoE ability that is using the magic circle */
	UPROPERTY(BlueprintReadOnly, Category = "MagicCircle")
	int32 AbilityLevel = 1;
};
