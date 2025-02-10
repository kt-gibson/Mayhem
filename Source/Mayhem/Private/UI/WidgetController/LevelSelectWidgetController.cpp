// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "AbilitySystem/Abilities/MayhemPassiveAbilityCard.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/Data/LevelSelectInfo.h"

void ULevelSelectWidgetController::BroadcastInitialValues()
{
	//Loop an arbitrary amount (using 3 for now) and get a random draw for each iteration to send to widget
	//Also store these values for later
	//Because LevelSelectInfo is loaded at runtime we need to make sure it actually finishes loading before accessing or we get a nullptr error.
	if (LevelSelectInfo.IsPending())
		LevelSelectInfo.LoadSynchronous();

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

	//This delegate broadcasts the map name, which will eventually be used in MayhemGameMode to find the correct level to load
	SendMapToActorDelegate.Broadcast(LevelSelectInfo->LevelOptions[LevelSelectIndex].MapName);

	ReceiveInteractionDelegate.Broadcast();

	/*
		TODO:
		1. Create a function that will create the Card HUD widget
			a. Card HUD will prompt player whether they want to challenge the incoming world modifiers
			- If yes then it will begin the process of drawing the hand for each player
			- If no it will draw x number of gameplay effects and pass those off to the next level as GEs to be applied on each enemy when they BeginPlay
			b. Also need a EditDefaultsOnly widget reference so that the card HUD is created correctly.
		2. Will need functions to handle both of the above options
	*/
}

void ULevelSelectWidgetController::GetPlayerHand()
{
	const TArray<FGameplayAbilitySpec> Abilities = GetMayhemASC()->GetActivatableAbilities();
	int32 CurrentHandCount = 0;

	for (const FGameplayAbilitySpec& AbilitySpec : Abilities)
	{
		if (UMayhemPassiveAbilityCard* PassiveAbility = Cast<UMayhemPassiveAbilityCard>(AbilitySpec.Ability.Get()))
		{
			FPackagedCardData IndividualCardData = PassiveAbility->GetCardData();
			CardDataDelegate.Broadcast(IndividualCardData.Title, IndividualCardData.Description, IndividualCardData.CardOwnerTag, //TODO Add in effect tag
				IndividualCardData.Health, IndividualCardData.Damage, true);
			CurrentHandCount++;
		}

		if (CurrentHandCount >= MaxHandSize)
			return;
	}
}

void ULevelSelectWidgetController::GetEnemyHand()
{
	for (int32 i = 0; i < MaxEnemyHandSize; i++)
	{
		//TODO - Modify delegate to pass a bool indicating whether this is player or enemy. Info is the same so reuse the same delegate
		FPackagedEnemyCardData EnemyCardData = CardData->DrawEnemyCard();
		CardDataDelegate.Broadcast(EnemyCardData.EnemyCardDataInfo.Title, EnemyCardData.EnemyCardDataInfo.Description, //TODO Add in effect tag
			EnemyCardData.EnemyCardDataInfo.CardOwnerTag, EnemyCardData.EnemyCardDataInfo.Health, EnemyCardData.EnemyCardDataInfo.Damage, false);
	}
}
