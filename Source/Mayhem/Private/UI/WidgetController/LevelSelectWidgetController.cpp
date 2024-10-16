// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "AbilitySystem/Data/LevelSelectInfo.h"

void ULevelSelectWidgetController::BroadcastInitialValues()
{
	//Loop an arbitrary amount (using 3 for now) and get a random draw for each iteration to send to widget
	//Also store these values for later
	if (StoredIndices.Num() > 0)
	{
		for (int32 i = 0; i < StoredIndices.Num(); i++)
		{
			LevelDescriptionDelegate.Broadcast(LevelSelectInfo->LevelOptions[i].Title, LevelSelectInfo->LevelOptions[i].Description, i);
		}
	}
	else
	{
		for (int32 i = 0; i < 3; i++)
		{
			const int32 RandomMapDraw = FMath::RandRange(0, LevelSelectInfo->LevelOptions.Num() - 1);
			LevelDescriptionDelegate.Broadcast(LevelSelectInfo->LevelOptions[RandomMapDraw].Title, LevelSelectInfo->LevelOptions[RandomMapDraw].Description, RandomMapDraw);
			StoredIndices.Add(RandomMapDraw);
		}
	}
}

void ULevelSelectWidgetController::HandleLevelSelection(int32 LevelSelectIndex)
{
	//Broadcast delegate to portal actor, disable ability to open level select again, and clear out indices array
	StoredIndices.Empty();

	//Delegates do not handle soft object pointers. Convert the map pointer to an object path, which will be reconstructed by the listener.
	FSoftObjectPath LevelPath = LevelSelectInfo->LevelOptions[LevelSelectIndex].Map.ToSoftObjectPath();
	SendMapToActorDelegate.Broadcast(LevelPath);

	ReceiveInteractionDelegate.Broadcast();
}
