// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ScalableFloat.h"
#include "GameplayTagContainer.h"
#include "SpellLevelUpInfo.generated.h"

USTRUCT(BlueprintType)
struct FMayhemSpellLevelUpInfo
{
	GENERATED_BODY()

	//UPROPERTY(EditDefaultsOnly)
	//FGameplayTag AbilityTag;

	UPROPERTY(EditDefaultsOnly)
	FScalableFloat XPCurveTable;
};

/**
 * 
 */
UCLASS()
class MAYHEM_API USpellLevelUpInfo : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	//TArray<FMayhemSpellLevelUpInfo> SpellLevelUpInformation;
	TMap<FGameplayTag, FMayhemSpellLevelUpInfo> SpellLevelUpInfoMap;

	int32 FindXPForLevel(FGameplayTag KeyTag, int32 Level) const;

	bool IsValidLevel(FGameplayTag KeyTag, int32 Level) const;

};
