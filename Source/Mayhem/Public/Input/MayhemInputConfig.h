// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "MayhemInputConfig.generated.h"

USTRUCT(BlueprintType)
struct FMayhemInputAction //This is an input definition struct to associate abilities with an input
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	const class UInputAction* InputAction = nullptr;
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag InputTag = FGameplayTag();
};

/**
 * 
 *	UMayhemInputConfig
 * 
 *	This data asset will store input configs that can be used by UMayhemInputComponent to define bindings for ability activations
 */
UCLASS()
class MAYHEM_API UMayhemInputConfig : public UDataAsset
{
	GENERATED_BODY()
	
public:
	const UInputAction* FindAbilityInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound = false) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FMayhemInputAction> AbilityInputActions;

};
