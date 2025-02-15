// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "AbilitySystem/Abilities/MayhemPassiveAbilityCard.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/Data/LevelSelectInfo.h"
#include "UI/Widget/MayhemUserWidget.h"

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
		FPackagedEnemyCardData EnemyCardData = CardData->DrawEnemyCard();
		CardDataDelegate.Broadcast(EnemyCardData.EnemyCardDataInfo.Title, EnemyCardData.EnemyCardDataInfo.Description, //TODO Add in effect tag
			EnemyCardData.EnemyCardDataInfo.CardOwnerTag, EnemyCardData.EnemyCardDataInfo.Health, EnemyCardData.EnemyCardDataInfo.Damage, false);
	}
}

EAIActionDecision ULevelSelectWidgetController::GetAIMoveDecision(const TArray<FAbstractCardData>& PlayerCardsInPlay,
	const TArray<FAbstractCardData>& EnemyCardsInPlay, const TArray<FAbstractCardData>& EnemyHand)
{
	int32 AttackWeight = 0;
	int32 DrawCardWeight = 0;

	//1. No cards in play. This is an automatic action to play a card
	if (EnemyCardsInPlay.Num() == 0)
		return EAIActionDecision::Draw_Card;

	//2. Evaluate enemy hand in play vs. player hand in play. If there is a big card discrepancy favor drawing cards
	if (PlayerCardsInPlay.Num() - EnemyCardsInPlay.Num() > 2) //If card discrepancy is greater than 2 we need to draw up to match
		return EAIActionDecision::Draw_Card;

	//3. Evaluate whether I want to attack

	//4. Evaluate whether I want to play a card

	//5. If I am attacking, what card is attacking and what is my target?

	//6. If I am drawing a card, what card am I picking?

	//Double check what return type I can use. Should I return a struct? Eg. Action I want to take, and any relevant indicies for decisions
	return EAIActionDecision::End_Turn; //Fallout case - if we didn't determine any action just end the turn.
}

int32 ULevelSelectWidgetController::GetAttackWeight(const TArray<FAbstractCardData>& PlayerCardsInPlay, const TArray<FAbstractCardData>& EnemyCardsInPlay)
{
	//Attack weighting considerations

	//1. What is my card play advantage?

	//2. What is my overall card HP vs player card HP? Do I have enough HP advantage to justify attacking?
	//Note - this is just weighting out an attack. A separate function will check what is the optimal attack to make

	//3. What attack / on destruct effects do I have? Is there any advantage in using those effects?

	//4. How much damage can I do, factoring in on attack and on destruct effects?

	return 0;
}

int32 ULevelSelectWidgetController::GetDrawCardWeight(const TArray<FAbstractCardData>& PlayerCardsInPlay, const TArray<FAbstractCardData>& EnemyCardsInPlay, const TArray<FAbstractCardData>& EnemyHand)
{
	//1. What options do I have in my hand? Basically weight the card tags and their related effects
	//Need to factor in card effect, card damage, card hp in whether to play a certain card - this is handled by card picker and not weight function

	//2. What is the card hp?

	//3. What is the card damage?

	//4. What type of effect is there?

	return 0;
}
