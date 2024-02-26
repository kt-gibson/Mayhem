// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "MayhemGameplayAbilityBase.generated.h"

/**
 * 
 */
UCLASS()
class MAYHEM_API UMayhemGameplayAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	FGameplayTag StartupInputTag;

	//UPROPERTY(EditDefaultsOnly, Category = "Ability")
	//bool bActivateAbilityOnGranted = false;

	virtual FString GetDescription(int32 Level);
	virtual FString GetNextLevelDescription(int32 Level);
	static FString GetLockedDescription(int32 Level);
	//virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

protected:
	float GetCost(float InLevel = 1.f) const;
	float GetCooldown(float InLevel = 1.f) const;

};
