// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/CardData.h"

FPackagedCardData UCardData::DrawPlayerCard()
{
	FPackagedCardData PackagedCardData = FPackagedCardData();

	GetRandomCard(PackagedCardData);

	return PackagedCardData;
}

FPackagedEnemyCardData UCardData::DrawEnemyCard()
{
	FPackagedEnemyCardData PackagedCardData = FPackagedEnemyCardData();

	GetRandomCard(PackagedCardData.EnemyCardDataInfo);
	GetRandomEffect(PackagedCardData.EnemyCardEffectInfo);

	return PackagedCardData;
}

void UCardData::GetRandomCard(FPackagedCardData& PackagedCardData)
{
	//1. Get random card from FCardDataInfo
	const int32 CardIdx = FMath::RandRange(0, CardDataArray.Num() - 1);
	PackagedCardData.CardTitle = CardDataArray[CardIdx].CardTitle;
	PackagedCardData.CardDescription = CardDataArray[CardIdx].CardDescription;
	PackagedCardData.CardOwnerTag = CardDataArray[CardIdx].CardOwnerTag; // Enemy draws do not care about owner as they will be played directly. This tag is purely for checking drag and drop responses.
	PackagedCardData.CardTypeTag = CardDataArray[CardIdx].CardTypeTag;

	//2. Get the random health
	PackagedCardData.MaxHealth = FMath::RandRange(CardAttributes.MinHP, CardAttributes.MaxHP);
	PackagedCardData.Health = PackagedCardData.MaxHealth;

	//3. Get the random damage
	PackagedCardData.Damage = FMath::RandRange(CardAttributes.MinDmg, CardAttributes.MaxDmg);
}

void UCardData::GetRandomEffect(FEnemyGameplayEffectInfo& EffectInfo)
{
	const int32 EffectIdx = FMath::RandRange(0, EnemyCardDataArray.Num() - 1);
	EffectInfo = EnemyCardDataArray[EffectIdx];
}
