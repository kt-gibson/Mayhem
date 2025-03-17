// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "AbilitySystem/Abilities/MayhemPassiveAbilityCard.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/Data/LevelSelectInfo.h"
//#include "UI/Widget/MayhemUserWidget.h"
#include "MayhemGameplayTags.h"
#include "Game/MayhemGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UI/WidgetController/SpellMenuWidgetController.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"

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
			FGameplayTag AbilityTag = PassiveAbility->AbilityTags.GetGameplayTagArray()[0]; //Assuming that abilities only have 1 tag but idk if this is the case

			//TODO: 2025-02-17 - Need to have three tags broadcast: 1. Owner Tag; 2. Card Effect Tag (needed by AI evaluation); 3. Meta Effect (this is associated ability for player, GE for enemy)
			FPackagedCardData IndividualCardData = PassiveAbility->GetCardData();
			//CardDataDelegate.Broadcast(IndividualCardData.CardTitle, IndividualCardData.CardDescription, IndividualCardData.CardOwnerTag, AbilityTag/*IndividualCardData.CardEffectTag*/,
			//	IndividualCardData.CardTypeTag, IndividualCardData.Health, IndividualCardData.Damage, true);
			//CurrentHandCount++;

			//Test block 2025-03-11
			FCardDisplayData CardDisplayData;
			CardDisplayData.CardTitle = IndividualCardData.CardTitle;
			CardDisplayData.CardDescription = IndividualCardData.CardDescription;
			CardDisplayData.CardImage = IndividualCardData.CardImage;
			CardDisplayData.CardBackgroundColor = IndividualCardData.CardBackgroundColor;
			CardDisplayData.CardOwnerTag = IndividualCardData.CardOwnerTag;
			CardDisplayData.CardGameplayEffectTag = AbilityTag;
			CardDisplayData.CardAttributeTag = IndividualCardData.CardTypeTag;
			CardDisplayData.CardHealth = IndividualCardData.Health;
			CardDisplayData.CardDamage = IndividualCardData.Damage;
			CardDisplayData.isPlayer = true;

			SendCardDataDelegate.Broadcast(CardDisplayData);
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
		//CardDataDelegate.Broadcast(EnemyCardData.EnemyCardDataInfo.CardTitle, EnemyCardData.EnemyCardDataInfo.CardDescription, //TODO Add in effect tag
		//	EnemyCardData.EnemyCardDataInfo.CardOwnerTag, EnemyCardData.EnemyCardEffectInfo.GameplayEffectTag,
		//	EnemyCardData.EnemyCardDataInfo.CardTypeTag, EnemyCardData.EnemyCardDataInfo.Health, EnemyCardData.EnemyCardDataInfo.Damage, false);

		//Test block 2025-03-11
		FCardDisplayData CardDisplayData;
		CardDisplayData.CardTitle = EnemyCardData.EnemyCardDataInfo.CardTitle;
		CardDisplayData.CardDescription = EnemyCardData.EnemyCardDataInfo.CardDescription;
		CardDisplayData.CardImage = EnemyCardData.EnemyCardDataInfo.CardImage;
		CardDisplayData.CardBackgroundColor = EnemyCardData.EnemyCardDataInfo.CardBackgroundColor;
		CardDisplayData.CardOwnerTag = EnemyCardData.EnemyCardDataInfo.CardOwnerTag;
		CardDisplayData.CardGameplayEffectTag = EnemyCardData.EnemyCardEffectInfo.GameplayEffectTag;
		CardDisplayData.CardAttributeTag = EnemyCardData.EnemyCardDataInfo.CardTypeTag;
		CardDisplayData.CardHealth = EnemyCardData.EnemyCardDataInfo.Health;
		CardDisplayData.CardDamage = EnemyCardData.EnemyCardDataInfo.Damage;
		CardDisplayData.isPlayer = false;

		SendCardDataDelegate.Broadcast(CardDisplayData);
	}
}

FAIDecision ULevelSelectWidgetController::GetAIMoveDecision(const TArray<FAbstractCardData>& PlayerCardsInPlay,
	const TArray<FAbstractCardData>& AICardsInPlay, const TArray<FAbstractCardData>& AIHand)
{
	int32 AttackWeight = 0;
	int32 DrawCardWeight = 0;
	FAIDecision AIDecision;

	//Base case - If AI has nothing in play and has nothing in hand then return the end turn action.
	if (AICardsInPlay.Num() == 0 && AIHand.Num() == 0)
	{
		AIDecision.AIDecision = EAIActionDecision::End_Turn;
		return AIDecision;
	}

	//1. No cards in play. This is an automatic action to play a card
	if (AICardsInPlay.Num() == 0)
		AIDecision.AIDecision = EAIActionDecision::Play_Card;

	//2. Evaluate enemy hand in play vs. player hand in play. If there is a big card discrepancy favor drawing cards
	//Add in check for END_TURN as this means we haven't decided yet.
	if (PlayerCardsInPlay.Num() - AICardsInPlay.Num() > 2 && AIDecision.AIDecision == EAIActionDecision::End_Turn) //If card discrepancy is greater than 2 we need to draw up to match
		AIDecision.AIDecision = EAIActionDecision::Play_Card;

	//Possible TODO: Default to attack or at least highly favor it if we outnumber player hand
	//If the player has no cards in play dump everything in play to the realm discard
	//Add in check for END_TURN as this means we haven't decided yet.
	if (PlayerCardsInPlay.Num() == 0 && AIDecision.AIDecision == EAIActionDecision::End_Turn)
		AIDecision.AIDecision = EAIActionDecision::Realm_Discard;
	
	//Only do the weighted decision making if we haven't already made a choice to draw a card
	if (AIDecision.AIDecision == EAIActionDecision::End_Turn)
	{
		//3. Evaluate whether I want to attack
		AttackWeight += GetAttackWeight(PlayerCardsInPlay, AICardsInPlay);

		//4. Evaluate whether I want to play a card
		DrawCardWeight += GetDrawCardWeight(PlayerCardsInPlay, AICardsInPlay, AIHand);

		//Overall weighted random choice
		int32 RandomInt = FMath::RandRange(0, (AttackWeight + DrawCardWeight) - 1);
		//int32 AccumulatedWeight = 0;

		//Check if the accumulated random int rolled is less than the attackweight value. If so attack. If not draw a card.
		if (RandomInt < AttackWeight)
			AIDecision.AIDecision = EAIActionDecision::Attack;
		else
			AIDecision.AIDecision = EAIActionDecision::Play_Card;
	}

	//5. If I am attacking, what card is attacking and what is my target?
	if (AIDecision.AIDecision == EAIActionDecision::Attack)
	{
		//For now just get a random card to target and use
		int32 Idx = FMath::RandRange(0, PlayerCardsInPlay.Num() - 1);
		AIDecision.AIChosenTargetCardIdx = Idx;

		Idx = FMath::RandRange(0, AICardsInPlay.Num() - 1);
		AIDecision.AIChosenAttackCardIdx = Idx;
	}

	//6. If I am drawing a card, what card am I picking?
	if (AIDecision.AIDecision == EAIActionDecision::Play_Card)
	{
		//For now just get a random card to draw
		AIDecision.AIChosenAttackCardIdx = FMath::RandRange(0, AIHand.Num() - 1);
		//TODO: Set the target card if we're playing a card that requires a target (friend or foe)
	}

	if (AIDecision.AIDecision == EAIActionDecision::Play_Card)
	{
		//TODO: Pick most powerful effect to play but for now just get it randomly
		//TODO: Have to check if the given card can even attack
		AIDecision.AIChosenAttackCardIdx = FMath::RandRange(0, AICardsInPlay.Num() - 1);
	}

	if (AIDecision.AIDecision == EAIActionDecision::Realm_Discard)
	{
		//TODO: Pick most powerful effect to discard first but for now just get randomly
		AIDecision.AIChosenAttackCardIdx = FMath::RandRange(0, AICardsInPlay.Num() - 1);
	}

	//Double check what return type I can use. Should I return a struct? Eg. Action I want to take, and any relevant indicies for decisions
	return AIDecision; //Fallout case - if we didn't determine any action just end the turn. Shouldn't hit this.
}

int32 ULevelSelectWidgetController::GetAttackWeight(const TArray<FAbstractCardData>& PlayerCardsInPlay, const TArray<FAbstractCardData>& AICardsInPlay)
{
	int32 OverallAttackScore = 0;

	//Attack weighting considerations
	//1. What is my card play advantage? Get the overall card difference, positive or negative, and add to score
	OverallAttackScore += (AICardsInPlay.Num() - PlayerCardsInPlay.Num()) * 2;

	//2. What is my overall card HP vs player card HP? Do I have enough HP advantage to justify attacking?
	//Note - this is just weighting out an attack. A separate function will check what is the optimal attack to make
	//Do I have more overall HP than opposing player damage?
	int32 AICardHealth = 0;
	int32 PlayerDmg = 0;

	for (int32 i = 0; i < AICardsInPlay.Num(); i++)
	{
		//Only factor in cards that can attack
		if (AICardsInPlay[i].bCanAttack)
			AICardHealth += AICardsInPlay[i].CardHealth + AICardsInPlay[i].CardShield;
	}

	for (int32 i = 0; i < PlayerCardsInPlay.Num(); i++)
	{
		PlayerDmg += PlayerCardsInPlay[i].CardDamage;
	}

	OverallAttackScore += (AICardHealth - PlayerDmg);

	int32 AICardDmg = 0;
	int32 PlayerCardHealth = 0;
	//Do the same calculation in reverse - how much more damage can I do than player card HP?
	for (int32 i = 0; i < AICardsInPlay.Num(); i++)
	{
		//Only factor in cards that can attack
		if (AICardsInPlay[i].bCanAttack)
			AICardDmg += AICardsInPlay[i].CardDamage;
	}

	for (int32 i = 0; i < PlayerCardsInPlay.Num(); i++)
	{
		PlayerCardHealth += PlayerCardsInPlay[i].CardHealth + PlayerCardsInPlay[i].CardShield;
	}

	OverallAttackScore += (AICardDmg - PlayerCardHealth);

	//3. What attack / on destruct effects do I have? Is there any advantage in using those effects?
	int32 AICardEffectWeight = 0;

	for (int32 i = 0; i < AICardsInPlay.Num(); i++)
	{
		AICardEffectWeight += GetOffensiveCardEffectWeight(AICardsInPlay[i].CardDataEffectTag);
	}

	OverallAttackScore += AICardEffectWeight;

	//4. How many cards could I destroy if I attacked? This should be heavily favored as the overall AI goal is to get player hand empty so cards
	//can move into the realm gate discard pile.
	int32 CardDestroyWeight = 0;

	for (int32 i = 0; i < AICardsInPlay.Num(); i++)
	{
		for (int32 j = 0; j < PlayerCardsInPlay.Num(); j++)
		{
			//Eg. hp 5 / dmg 2 = 3; hp 2 / dmg 5 = -3; Lower overall number means the attack is more likely to destroy a card
			//Choosing arbitrary threshold of 2 for now to determine if this is valuable. Basically if resulting card HP is 1 or less favor the attack
			if (AICardsInPlay[i].bCanAttack && ((PlayerCardsInPlay[j].CardHealth + PlayerCardsInPlay[j].CardShield) - AICardsInPlay[i].CardDamage) < 2)
			{
				//If we have more cards in play that could attack use this as a multiplier to favor attacking
				int32 CardAttackMultiplier = 1;
				for (int32 k = 0; k < AICardsInPlay.Num(); k++)
					if (k != i && AICardsInPlay[i].bCanAttack)
						CardAttackMultiplier++;

				CardDestroyWeight += 2 * CardAttackMultiplier;
			}
		}
	}

	OverallAttackScore += CardDestroyWeight;

	return OverallAttackScore;
}

int32 ULevelSelectWidgetController::GetDrawCardWeight(const TArray<FAbstractCardData>& PlayerCardsInPlay,
	const TArray<FAbstractCardData>& AICardsInPlay, const TArray<FAbstractCardData>& AIHand)
{
	int32 OverallDrawScore = 0;

	/*
		Current naive approach
		Simply add together all the attributes of each card in the hand and return that weight.

		Future iterations will require the following:

		1. Compare a card effect against the hand states and see if it's ACTUALLY a good choice

		2. Favor playing higher damage / higher health cards
	*/
	for (int32 i = 0; i < AIHand.Num(); i++)
	{
		//1. What options do I have in my hand? Basically weight the card tags and their related effects
		//Need to factor in card effect, card damage, card hp in whether to play a certain card - this is handled by card picker and not weight function

		//2. What is the card hp?
		OverallDrawScore += AIHand[i].CardHealth + AIHand[i].CardShield;

		//3. What is the card damage?
		OverallDrawScore += AIHand[i].CardDamage;

		//4. What type of effect is there?
		OverallDrawScore += GetPlayCardEffectWeight(AIHand[i].CardDataEffectTag);

		//TODO: Recalculate effects based on play area states
	}

	return OverallDrawScore;
}

int32 ULevelSelectWidgetController::GetOffensiveCardEffectWeight(const FGameplayTag& CardEffectTag)
{
	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();
	
	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_BattleForged))
		return 10; //BattleForged gives +hp and +dmg per damage point received to favor getting it to attack

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Detonate))
		return 5; //Small favor to blowing up and doing damage

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Swipe))
		return 10; //Swipe does damage to adjacent cards

	return 0;
}

int32 ULevelSelectWidgetController::GetPlayCardEffectWeight(const FGameplayTag& CardEffectTag)
{
	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Aegis))
		return 5;

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Armorer))
		return 5;

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_BattleForged))
		return 7;

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_CommandingPresence))
		return 7;

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Detonate))
		return 5;

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Invigorate))
		return 5; //Will need to recalculate this weight depending on whether having additional AP is desired.

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Martyr))
		return 10; //Might need to recalculate depending on cards in play

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_MassHeal))
		return 10; //Recalculate might be needed depending on number of cards in play

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Mimic))
		return 5; //Will need to recalculate based on cards that are in play

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Rejuvination))
		return 7;

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Rush))
		return 10;

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Sabotage))
		return 7; //Recalculate depending on cards in play

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Swipe))
		return 10;

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Weaponsmith))
		return 7; //Only play this if there are cards in play

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_WellOfPower))
		return 10; //Should favor this more if there are other cards to protect it

	if (CardEffectTag.MatchesTagExact(GameplayTags.TCG_CardEffect_Withdraw))
		return 5; //Only play this in relation to cards in play

	return 0;
}

void ULevelSelectWidgetController::DestroyPerk(const FGameplayTag& PerkToDestroyTag)
{
	const bool bSuccess = GetMayhemASC()->RemovePerkByTag(PerkToDestroyTag);

	//TODO: If we failed removing this just crash the game with a custom message. This should never fail.
}

void ULevelSelectWidgetController::GetCardGlobeData(const FGameplayTag& AbilityTag, const FGameplayTag& EffectTag, FString& OutTitle,
	FString& OutDescription, UTexture2D*& OutIcon)
{
	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();
	//If AbilityTag is set and EffectTag is not set then this means we get the perk data from ability info / spell menu widget controller
	if (!AbilityTag.MatchesTagExact(GameplayTags.Abilities_None) && EffectTag.MatchesTagExact(GameplayTags.Abilities_None))
	{
		//We're needing the texture2d from AbilityInfo but it's const. In this instance we are returning by ref so can't have Icon be const
		//Therefore it must be stored locally and have the const cast away.
		const UTexture2D* ConstIcon = AbilityInfo->FindAbilityInfoForTag(AbilityTag).Icon;
		OutIcon = const_cast<UTexture2D*>(ConstIcon);

		//Get the spell menu widget controller from the Ability System BP Library so that we can use it to get the title and description
		UMayhemAbilitySystemBPLibrary::GetSpellMenuWidgetController(this)->GetAbilityDescription(AbilityTag, OutTitle, OutDescription);
	}
	//If AbilityTag is not set and EffectTag is set then this means we get the effect data from card info
	else if (AbilityTag.MatchesTagExact(GameplayTags.Abilities_None) && !EffectTag.MatchesTagExact(GameplayTags.Abilities_None))
	{
		CardData->GetRealmEffectInfoByTag(EffectTag, OutTitle, OutDescription, OutIcon);
	}
}

void ULevelSelectWidgetController::SaveRealmEffectTags(TArray<FGameplayTag>& EffectTags)
{
	if (EffectTags.Num() > 0)
	{
		if (UMayhemGameInstance* MayhemGI = Cast<UMayhemGameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
		{
			MayhemGI->SetRealmEffectTags(EffectTags);
		}
	}
}
