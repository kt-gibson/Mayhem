// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "RealmEffectData.generated.h"

class UGameplayEffect;

USTRUCT(BlueprintType)
struct FRealmEffectMapping
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag RealmEffectTag;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> RealmGameplayEffect;
};

/**
 * 
 */
UCLASS()
class MAYHEM_API URealmEffectData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	TArray<FRealmEffectMapping> RealmEffectMappings;

	TSubclassOf<UGameplayEffect> GetRealmGameplayEffectFromTag(FGameplayTag& RealmTag);
	
};
