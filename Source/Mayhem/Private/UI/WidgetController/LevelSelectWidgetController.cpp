// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/LevelSelectWidgetController.h"

void ULevelSelectWidgetController::BroadcastInitialValues()
{
	//Loop an arbitrary amount (using 3 for now) and get a random draw for each iteration to send to widget
	//Also store these values for later
	if (StoredIndices.Num() > 0)
	{
		for (int32 i = 0; i < StoredIndices.Num(); i++)
		{
			LevelDescriptionDelegate.Broadcast(LevelOptions[i].Title, LevelOptions[i].Description, i);
		}
	}
	else
	{
		for (int32 i = 0; i < 3; i++)
		{
			const int32 RandomMapDraw = FMath::RandRange(0, LevelOptions.Num() - 1);
			LevelDescriptionDelegate.Broadcast(LevelOptions[RandomMapDraw].Title, LevelOptions[RandomMapDraw].Description, RandomMapDraw);
			StoredIndices.Add(RandomMapDraw); //Note: Clear this out when confirm button is pressed and do not allow redraw if they open menu again
		}
	}
}

void ULevelSelectWidgetController::HandleLevelSelection(int32 LevelSelectIndex)
{
	//TODO: Broadcast delegate to portal actor, disable ability to open level select again, and clear out indices array
	StoredIndices.Empty();
	SendMapToActorDelegate.Broadcast(LevelOptions[LevelSelectIndex].Map);
	ReceiveInteractionDelegate.Broadcast();
}
