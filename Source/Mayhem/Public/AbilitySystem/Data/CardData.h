// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "CardData.generated.h"

class UGameplayEffect;

USTRUCT(BlueprintType)
struct FCardDataInfo //This is the representation of a card as it will exist in the UI
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Default></>");

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag CardOwnerTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag CardEffectTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const UTexture2D> CardImage = nullptr;

	UPROPERTY(EditDefaultsOnly)
	FLinearColor CardBackgroundColor;
};

USTRUCT(BlueprintType)
struct FPackagedCardData //This is the packaged copy of a card that is used by Player and Enemy. It's used in card AI
{
	GENERATED_BODY()

	FString Title;

	FString Description;

	FGameplayTag CardOwnerTag;

	FGameplayTag CardEffectTag;

	int32 Health;

	int32 MaxHealth;

	int32 Damage;

	TObjectPtr<const UTexture2D> CardImage;

	FLinearColor CardBackgroundColor;
};

/*USTRUCT(BlueprintType)
struct FEnemyCardDataInfo
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Default></>");

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag CardTag = FGameplayTag();
};*/

USTRUCT(BlueprintType)
struct FEnemyCardEffectInfo //This is the gameplay effect information attached to an enemy card. It has no bearing on the card battler game
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Default></>");

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag EffectTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const UTexture2D> Card = nullptr; //This is the card texture

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> EnemyCardEffect; //TODO - MAKE THIS A TAG INSTEAD. WHEN NEW LEVEL LOADS IT WILL CHECK ARRAY OF GE TAGS AND SEE WHAT NEEDS TO BE APPLIED
};

USTRUCT(BlueprintType)
struct FPackagedEnemyCardData
{
	GENERATED_BODY()

	FPackagedCardData EnemyCardDataInfo = FPackagedCardData();

	FEnemyCardEffectInfo EnemyCardEffectInfo = FEnemyCardEffectInfo();
};

USTRUCT(BlueprintType)
struct FCardAttributes
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	int32 MaxHP = 4;

	UPROPERTY(EditDefaultsOnly)
	int32 MinHP = 1;

	UPROPERTY(EditDefaultsOnly)
	int32 MaxDmg = 3;

	UPROPERTY(EditDefaultsOnly)
	int32 MinDmg = 1;
};

/**
 * 
 *	CardData
 * 
 *	This data asset class contains the shared TCG card info that CAN be applied to a player passive ability OR an enemy level select card.
 *	The data is needed for the card battling element in level select functionality.
 * 
 *	As of 2025-01-20 this class will be referenced by the MayhemPlayerState for use in the perk system and in the LevelSelectInfo class for determining potential enemy buffs
 */
UCLASS()
class MAYHEM_API UCardData : public UDataAsset
{
	GENERATED_BODY()
	
public:
	FPackagedCardData DrawPlayerCard();
	FPackagedEnemyCardData DrawEnemyCard();
	
	UPROPERTY(EditDefaultsOnly)
	TArray<FCardDataInfo> CardDataArray;

	UPROPERTY(EditDefaultsOnly)
	TArray<FEnemyCardEffectInfo> EnemyCardDataArray;

	UPROPERTY(EditDefaultsOnly)
	FCardAttributes CardAttributes;

private:
	void GetRandomCard(FPackagedCardData& PackagedCardData);
	void GetRandomEffect(FEnemyCardEffectInfo& EffectInfo);

};
