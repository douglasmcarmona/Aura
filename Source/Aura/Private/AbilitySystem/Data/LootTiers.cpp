// Gameplay Ability System Course - Aura


#include "AbilitySystem/Data/LootTiers.h"

TArray<FLootItem> ULootTiers::GetLootItems() const
{
	TArray<FLootItem> ReturnedItems;

	for (const FLootItem& LootItem : LootItems)
	{
		for (int32 i = 0; i < LootItem.MaxSpawnCount; i++)
		{
			if (LootItem.SpawnChance >= FMath::FRandRange(0.f, 100.f))
			{
				FLootItem NewItem;
				NewItem.ItemClass = LootItem.ItemClass;
				NewItem.bLootLevelOverride = LootItem.bLootLevelOverride;
				ReturnedItems.Add(NewItem);
			}
		}
	}
	return ReturnedItems;
}
