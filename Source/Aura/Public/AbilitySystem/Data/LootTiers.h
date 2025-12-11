// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LootTiers.generated.h"


USTRUCT(BlueprintType)
struct FLootItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "LootTiers|Spawning")
	TSubclassOf<AActor> ItemClass;

	UPROPERTY(EditAnywhere, Category = "LootTiers|Spawning")
	float SpawnChance = 0.f;

	UPROPERTY(EditAnywhere, Category = "LootTiers|Spawning")
	int32 MaxSpawnCount = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "LootTiers|Spawning")
	bool bLootLevelOverride = true;
};
UCLASS()
class AURA_API ULootTiers : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "LootTiers|Spawning")
	TArray<FLootItem> GetLootItems() const;

	UPROPERTY(EditDefaultsOnly, Category = "LootTiers|Spawning")
	TArray<FLootItem> LootItems;
};
