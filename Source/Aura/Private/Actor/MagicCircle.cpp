// Gameplay Ability System Course - Aura

#include "Actor/MagicCircle.h"
#include "Components/DecalComponent.h"
#include "Net/UnrealNetwork.h"

AMagicCircle::AMagicCircle()
{
 	PrimaryActorTick.bCanEverTick = true;

	MagicCircleDecal = CreateDefaultSubobject<UDecalComponent>("MagicCircleDecal");	
	// MagicCircleDecal->SetupAttachment(GetRootComponent());
	SetRootComponent(MagicCircleDecal);
}

void AMagicCircle::SetDecalMaterial(UMaterialInterface* InDecalMaterialInterface)
{
	MagicCircleDecal->SetDecalMaterial(InDecalMaterialInterface);
}

void AMagicCircle::SetAbilityLevel(const int32 InAbilityLevel)
{
	AbilityLevel = InAbilityLevel;
}

void AMagicCircle::BeginPlay()
{
	Super::BeginPlay();	
}

void AMagicCircle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
