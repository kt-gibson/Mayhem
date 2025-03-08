// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MayhemGameplayTags.h"
#include "MayhemGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class MAYHEM_API UMayhemGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	void SetRealmEffectTags(TArray<FGameplayTag> RealmTags);
	TArray<FGameplayTag> GetRealmEffectTags() { return NextRealmLevelTags; }

	UPROPERTY()
	FName PlayerStartTag = FName();

	UPROPERTY()
	FString LoadSlotName = FString();

	UPROPERTY()
	int32 LoadSlotIndex = 0;

private:
	TArray<FGameplayTag> NextRealmLevelTags;

};
