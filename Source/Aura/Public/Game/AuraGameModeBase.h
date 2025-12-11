// Gameplay Ability System Course - Aura

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AuraGameModeBase.generated.h"

class ULootTiers;
class UAbilityInfo;
class UCharacterRoleInfo;
class UMVVM_LoadSlot;
class USaveGame;
class ULoadScreenSaveGame;

/**
 * Custom Game Mode class. It's the source of the main data assets used in most of Gameplay Mechanics as well as
 * responsible for handling the logic to save the game progress.
 */
UCLASS()
class AURA_API AAuraGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	/**
	 * Saves all the pertinent data about game progress on a specific slot.
	 * @param LoadSlot The view model containing the save data previously created (or loaded) when the game started
	 * @param SlotIndex The index of the slot on which the data is being saved
	 */
	void SaveSlotData(UMVVM_LoadSlot* LoadSlot, const int32 SlotIndex) const;

	/**
	 * Retrieves the save data. Used when loading game progress from disk
	 * @param SlotName The name of the slot used to save the data
	 * @param SlotIndex The index of the slot
	 * @return The loaded data related to the progress made on the game
	 */
	ULoadScreenSaveGame* GetSaveSlotData(const FString& SlotName, const int32 SlotIndex) const;

	/**
	 * Deletes the save game data from a slot
	 * @param SlotName The name of the slot
	 * @param SlotIndex The index of the slot
	 */
	static void DeleteSlot(const FString& SlotName, const int32 SlotIndex);

	/**
	 * Loads the player on a new level.
	 * @param Slot The slot being used by the current game instance. Contains the name of the map to travel to 
	 */
	void TravelToMap(const UMVVM_LoadSlot* Slot);

	/** GameModeBase override */
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

	/**
	 * 
	 * @param World 
	 * @param DestinationMapAssetName 
	 */
	void SaveWorldState(const UWorld* World, const FString& DestinationMapAssetName = FString("")) const;
	void LoadWorldState(const UWorld* World) const;
	ULoadScreenSaveGame* RetrieveInGameSaveData() const;
	void SaveInGameProgressData(ULoadScreenSaveGame* SaveObject) const;
	FString GetMapNameFromMapAssetName(const FString& MapAssetName) const;
	void PlayerDied(const ACharacter* DeadCharacter) const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Character Class Defaults")
	TObjectPtr<UCharacterRoleInfo> CharacterRoleInfo;

	UPROPERTY(EditDefaultsOnly, Category = "Ability Info")
	TObjectPtr<UAbilityInfo> AbilityInfo;

	UPROPERTY(EditDefaultsOnly, Category = "LootTiers")
	TObjectPtr<ULootTiers> LootTiers;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<USaveGame> LoadScreenSaveGameClass;

	UPROPERTY(EditDefaultsOnly)
	FString DefaultMapName;	

	UPROPERTY(EditDefaultsOnly)
	FName DefaultPlayerStartTag;

	UPROPERTY(EditDefaultsOnly)
	TMap<FString, TSoftObjectPtr<UWorld>> Maps;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> DefaultMap;

protected:
	virtual void BeginPlay() override;
	
};
