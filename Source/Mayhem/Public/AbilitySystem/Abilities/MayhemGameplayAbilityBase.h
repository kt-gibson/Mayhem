// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "MayhemGameplayAbilityBase.generated.h"

USTRUCT(BlueprintType)
struct FAbilityDescriptionInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Title;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Description;
};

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

	UPROPERTY(EditDefaultsOnly, Category = "Ability Info")
	FAbilityDescriptionInfo AbilityDescription;

	//UPROPERTY(EditDefaultsOnly, Category = "Ability")
	//bool bActivateAbilityOnGranted = false;

	virtual FString GetDescription(int32 Level);
	virtual FString GetNextLevelDescription(int32 Level);
	static FString GetLockedDescription(int32 Level);
	//virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	float GetCost(float InLevel = 1.f) const;
	float GetCooldown(float InLevel = 1.f) const;

	//These getters and setters are used by Mayhem ASC to calculate actual ability level ups and are merely data holders on the ability class
	float GetCurrentXP() const { return CurrentXP; };
	float GetCurrentLevel() const { return CurrentLevel; };

	void AddToCurrentXP(int32 InXP);
	void AddToCurrentLevel(int32 InLevel);

protected:

private:
	float CurrentXP = 0.f;
	float CurrentLevel = 1.f; // May want to have this return GetAbilityLevel() instead

};
