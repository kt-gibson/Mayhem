// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LevelSelectInfo.generated.h"

USTRUCT(BlueprintType)
struct FLevelOptions
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> Map;

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Default></>");
};

/**
 * 
 */
UCLASS()
class MAYHEM_API ULevelSelectInfo : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TArray<FLevelOptions> LevelOptions;
};
