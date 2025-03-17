// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/CardData.h"
#include "MayhemGameplayTags.h"

FPackagedCardData UCardData::DrawPlayerCard()
{
	FPackagedCardData PackagedCardData = FPackagedCardData();

	GetRandomCard(PackagedCardData, true);

	return PackagedCardData;
}

FPackagedEnemyCardData UCardData::DrawEnemyCard()
{
	FPackagedEnemyCardData PackagedCardData = FPackagedEnemyCardData();

	GetRandomCard(PackagedCardData.EnemyCardDataInfo, false);
	GetRandomEffect(PackagedCardData.EnemyCardEffectInfo);

	return PackagedCardData;
}

void UCardData::GetRealmEffectInfoByTag(const FGameplayTag& RealmTag, FString& OutTitle, FString& OutDescription, UTexture2D*& OutIcon)
{
	for (int32 i = 0; i < EnemyCardDataArray.Num(); i++)
	{
		if (EnemyCardDataArray[i].GameplayEffectTag.MatchesTagExact(RealmTag))
		{
			const UTexture2D* ConstIcon = EnemyCardDataArray[i].GameplayEffectIcon;
			OutIcon = const_cast<UTexture2D*>(ConstIcon);
			OutTitle = EnemyCardDataArray[i].GameplayEffectTitle;
			OutDescription = EnemyCardDataArray[i].GameplayEffectDescription;
			return;
		}
	}
}

void UCardData::GetRandomCard(FPackagedCardData& PackagedCardData, bool bIsPlayer)
{
	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

	//1. Get random card from FCardDataInfo
	const int32 CardIdx = FMath::RandRange(0, CardDataArray.Num() - 1);
	PackagedCardData.CardTitle = CardDataArray[CardIdx].CardTitle;
	PackagedCardData.CardDescription = CardDataArray[CardIdx].CardDescription;
	PackagedCardData.CardImage = CardDataArray[CardIdx].CardImage;
	PackagedCardData.CardBackgroundColor = CardDataArray[CardIdx].CardBackgroundColor;
	PackagedCardData.CardOwnerTag = bIsPlayer ? GameplayTags.TCG_Player : GameplayTags.TCG_Enemy;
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
