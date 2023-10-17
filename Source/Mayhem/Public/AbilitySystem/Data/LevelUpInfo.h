// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LevelUpInfo.generated.h"

USTRUCT(BlueprintType)
struct FMayhemLevelUpInfo
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	int32 LevelUpRequirement = 0;

	UPROPERTY(EditDefaultsOnly)
	int32 SpellPointAward = 1;
};

/**
 *	ULevelUpInfo
 * 
 *	This class houses the level up info struct and a simple function for checking what level an actor should be based on XP provided.
 */
UCLASS()
class MAYHEM_API ULevelUpInfo : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TArray<FMayhemLevelUpInfo> LevelUpInformation;

	int32 FindLevelForXP(int32 XP) const;

};
