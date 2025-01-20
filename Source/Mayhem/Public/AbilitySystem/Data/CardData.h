// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "CardData.generated.h"

USTRUCT(BlueprintType)
struct FCardDataInfo
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Default></>");

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag CardTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly)
	int32 Health;
	
	UPROPERTY(EditDefaultsOnly)
	int32 Damage;
};

USTRUCT(BlueprintType)
struct FCardAttributes
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	int32 maxHP;

	UPROPERTY(EditDefaultsOnly)
	int32 minHP;

	UPROPERTY(EditDefaultsOnly)
	int32 maxDmg;

	UPROPERTY(EditDefaultsOnly)
	int32 minDmg;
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
	UPROPERTY(EditDefaultsOnly)
	TArray<FCardDataInfo> CardDataArray;

	UPROPERTY(EditDefaultsOnly)
	FCardAttributes CardAttributes;

protected:


};
