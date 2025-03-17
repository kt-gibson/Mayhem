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
	FString CardTitle = TEXT("<Title></>");

	UPROPERTY(EditDefaultsOnly)
	FString CardDescription = TEXT("<Default></>");

	//UPROPERTY(EditDefaultsOnly)
	//FGameplayTag CardOwnerTag = FGameplayTag(); // 2025-03-02 - Setting this manually in the player / ai draw hand functions

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag CardTypeTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const UTexture2D> CardImage = nullptr;

	UPROPERTY(EditDefaultsOnly)
	FLinearColor CardBackgroundColor;
};

USTRUCT(BlueprintType)
struct FPackagedCardData //This is the packaged copy of a card that is used by Player and Enemy. It's used in card AI
{
	GENERATED_BODY()

	FString CardTitle;

	FString CardDescription;

	FGameplayTag CardOwnerTag;

	FGameplayTag CardTypeTag;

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
struct FEnemyGameplayEffectInfo //This is the gameplay effect information attached to an enemy card. It has no bearing on the card battler game
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FString GameplayEffectTitle = TEXT("<Title></>");

	UPROPERTY(EditDefaultsOnly)
	FString GameplayEffectDescription = TEXT("<Default></>");

	//UPROPERTY(EditDefaultsOnly)
	//FGameplayTag GameplayEffectTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const UTexture2D> GameplayEffectIcon = nullptr; //Icon to show on the card itself

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag GameplayEffectTag = FGameplayTag();
};

USTRUCT(BlueprintType)
struct FPackagedEnemyCardData
{
	GENERATED_BODY()

	FPackagedCardData EnemyCardDataInfo = FPackagedCardData();

	FEnemyGameplayEffectInfo EnemyCardEffectInfo = FEnemyGameplayEffectInfo();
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
	void GetRealmEffectInfoByTag(const FGameplayTag& RealmTag, FString& OutTitle, FString& OutDescription, UTexture2D*& OutIcon);
	
	UPROPERTY(EditDefaultsOnly)
	TArray<FCardDataInfo> CardDataArray;

	UPROPERTY(EditDefaultsOnly)
	TArray<FEnemyGameplayEffectInfo> EnemyCardDataArray;

	UPROPERTY(EditDefaultsOnly)
	FCardAttributes CardAttributes;

private:
	void GetRandomCard(FPackagedCardData& PackagedCardData, bool bIsPlayer);
	void GetRandomEffect(FEnemyGameplayEffectInfo& EffectInfo);

};
