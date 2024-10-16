// Copyright Epic Games, Inc. All Rights Reserved.


#include "MayhemGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "UI/ViewModel/MVVM_LoadSlot.h"
#include "Game/LoadScreenSaveGame.h"
#include "GameFramework/PlayerStart.h"
#include "Game/MayhemGameInstance.h"
#include "EngineUtils.h"
#include "Interaction/SaveInterface.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"
#include "MayhemLogChannels.h"

void AMayhemGameModeBase::SaveSlotData(UMVVM_LoadSlot* LoadSlot, int32 SlotIndex)
{
	if (UGameplayStatics::DoesSaveGameExist(LoadSlot->GetLoadSlotName(), SlotIndex))
	{
		UGameplayStatics::DeleteGameInSlot(LoadSlot->GetLoadSlotName(), SlotIndex);
	}
	USaveGame* SaveGameObject = UGameplayStatics::CreateSaveGameObject(LoadScreenSaveGameClass);
	ULoadScreenSaveGame* LoadScreenSaveGame = Cast<ULoadScreenSaveGame>(SaveGameObject);
	LoadScreenSaveGame->PlayerName = LoadSlot->GetPlayerName();
	LoadScreenSaveGame->SaveSlotStatus = Taken;
	LoadScreenSaveGame->MapName = LoadSlot->GetMapName();
	LoadScreenSaveGame->PlayerStartTag = LoadSlot->PlayerStartTag;

	UGameplayStatics::SaveGameToSlot(LoadScreenSaveGame, LoadSlot->GetLoadSlotName(), SlotIndex);
}

ULoadScreenSaveGame* AMayhemGameModeBase::GetSaveSlotData(const FString& SlotName, int32 SlotIndex) const
{
	USaveGame* SaveGameObject = nullptr;
	if (UGameplayStatics::DoesSaveGameExist(SlotName, SlotIndex))
	{
		SaveGameObject = UGameplayStatics::LoadGameFromSlot(SlotName, SlotIndex);
	}
	else
	{
		SaveGameObject = UGameplayStatics::CreateSaveGameObject(LoadScreenSaveGameClass);
	}
	
	ULoadScreenSaveGame* LoadScreenSaveGame = Cast<ULoadScreenSaveGame>(SaveGameObject);
	return LoadScreenSaveGame;
}

void AMayhemGameModeBase::DeleteSlot(const FString& SlotName, int32 SlotIndex)
{
	if (UGameplayStatics::DoesSaveGameExist(SlotName, SlotIndex))
	{
		UGameplayStatics::DeleteGameInSlot(SlotName, SlotIndex);
	}
}

ULoadScreenSaveGame* AMayhemGameModeBase::RetrieveInGameSaveData()
{
	UMayhemGameInstance* MayhemGameInstance = Cast<UMayhemGameInstance>(GetGameInstance());

	const FString InGameLoadSlotName = MayhemGameInstance->LoadSlotName;
	const int32 InGameLoadSlotIndex = MayhemGameInstance->LoadSlotIndex;

	return GetSaveSlotData(InGameLoadSlotName, InGameLoadSlotIndex);
}

void AMayhemGameModeBase::SaveInGameProgressData(ULoadScreenSaveGame* SaveObject)
{
	UMayhemGameInstance* MayhemGameInstance = Cast<UMayhemGameInstance>(GetGameInstance());

	const FString InGameLoadSlotName = MayhemGameInstance->LoadSlotName;
	const int32 InGameLoadSlotIndex = MayhemGameInstance->LoadSlotIndex;

	MayhemGameInstance->PlayerStartTag = SaveObject->PlayerStartTag;

	UGameplayStatics::SaveGameToSlot(SaveObject, InGameLoadSlotName, InGameLoadSlotIndex);
}

void AMayhemGameModeBase::SaveWorldState(UWorld* World) const
{
	FString WorldName = World->GetMapName();
	//Need to remove prefix characters
	WorldName.RemoveFromStart(World->StreamingLevelsPrefix);

	UMayhemGameInstance* MayhemGI = Cast<UMayhemGameInstance>(GetGameInstance());
	check(MayhemGI);

	if (ULoadScreenSaveGame* SaveGame = GetSaveSlotData(MayhemGI->LoadSlotName, MayhemGI->LoadSlotIndex))
	{
		//If SaveGame doesn't have any reference to the map being saved, add it in
		if (!SaveGame->HasMap(WorldName))
		{
			FSavedMap NewSavedMap;
			NewSavedMap.MapAssetName = WorldName;
			SaveGame->SavedMaps.Add(NewSavedMap);
		}

		FSavedMap SavedMap = SaveGame->GetSavedMapWithMapName(WorldName);
		SavedMap.SavedActors.Empty(); // Clear out all actors, it will be refilled

		//This solution can be optimized to not iterate over all actors
		for (FActorIterator It(World); It; ++It)
		{
			AActor* Actor = *It;

			if (!IsValid(Actor) || !Actor->Implements<USaveInterface>()) continue; //Skip this actor if it's pending kill or invalid for some reason OR doesn't implement save interface

			FSavedActor SavedActor;
			SavedActor.ActorName = Actor->GetFName();
			SavedActor.Transform = Actor->GetTransform();

			FMemoryWriter MemoryWriter(SavedActor.Bytes);

			//This is designed to serialize a uobject and fname as string data
			FObjectAndNameAsStringProxyArchive Archive(MemoryWriter, true);
			Archive.ArIsSaveGame = true; //Serializing through save game object

			Actor->Serialize(Archive);

			SavedMap.SavedActors.AddUnique(SavedActor);
		}

		for (FSavedMap& MapToReplace : SaveGame->SavedMaps)
		{
			if (MapToReplace.MapAssetName == WorldName)
			{
				MapToReplace = SavedMap;
			}
		}

		UGameplayStatics::SaveGameToSlot(SaveGame, MayhemGI->LoadSlotName, MayhemGI->LoadSlotIndex);
	}
}

void AMayhemGameModeBase::LoadWorldState(UWorld* World) const
{
	FString WorldName = World->GetMapName();
	//Need to remove prefix characters
	WorldName.RemoveFromStart(World->StreamingLevelsPrefix);

	UMayhemGameInstance* MayhemGI = Cast<UMayhemGameInstance>(GetGameInstance());
	check(MayhemGI);

	if (UGameplayStatics::DoesSaveGameExist(MayhemGI->LoadSlotName, MayhemGI->LoadSlotIndex))
	{
		ULoadScreenSaveGame* SaveGame = Cast<ULoadScreenSaveGame>(UGameplayStatics::LoadGameFromSlot(MayhemGI->LoadSlotName, MayhemGI->LoadSlotIndex));
		if (SaveGame == nullptr)
		{
			UE_LOG(LogMayhem, Error, TEXT("Failed to load slot"));
		}

		for (FActorIterator It(World); It; ++It)
		{
			AActor* Actor = *It;

			if (!Actor->Implements<USaveInterface>()) continue;

			for (FSavedActor SavedActor : SaveGame->GetSavedMapWithMapName(WorldName).SavedActors)
			{
				if (SavedActor.ActorName == Actor->GetFName())
				{
					if (ISaveInterface::Execute_ShouldLoadTransform(Actor))
					{
						Actor->SetActorTransform(SavedActor.Transform);
					}

					FMemoryReader MemoryReader(SavedActor.Bytes);

					FObjectAndNameAsStringProxyArchive Archive(MemoryReader, true);
					Archive.ArIsSaveGame = true;
					Actor->Serialize(Archive); // Converts binary bytes back into variables

					ISaveInterface::Execute_LoadActor(Actor);
				}
			}
		}
	}
}

void AMayhemGameModeBase::TravelToMap(UMVVM_LoadSlot* Slot)
{
	//Storing for now but not used at the moment
	const FString SlotName = Slot->GetLoadSlotName();
	const int32 SlotIndex = Slot->SlotIndex;

	UGameplayStatics::OpenLevelBySoftObjectPtr(Slot, Maps.FindChecked(Slot->GetMapName()));
}

TSoftObjectPtr<UWorld> AMayhemGameModeBase::GetMapToLoad(const FString& MapName)
{
	return Maps.FindChecked(MapName);
}

AActor* AMayhemGameModeBase::ChoosePlayerStart_Implementation(AController* Player)
{
	UMayhemGameInstance* MayhemGameInstance = Cast<UMayhemGameInstance>(GetGameInstance());

	TArray<AActor*> Actors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), Actors);
	if (Actors.Num() > 0)
	{
		AActor* SelectedActor = Actors[0];
		for (AActor* Actor : Actors)
		{
			if (APlayerStart* PlayerStart = Cast<APlayerStart>(Actor))
			{
				if (PlayerStart->PlayerStartTag == MayhemGameInstance->PlayerStartTag)
				{
					SelectedActor = PlayerStart;
					break;
				}
			}
		}
		return SelectedActor;
	}

	return nullptr;
}

void AMayhemGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	Maps.Add(DefaultMapName, DefaultMap);
	//Potential TODO: Add delegate bind here to Enemy Interface that will track kills and summon the boss when needed
}
