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
	virtual bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags,
		const FGameplayTagContainer* TargetTags,
		OUT FGameplayTagContainer* OptionalRelevantTags) const override;
	//virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	float GetCost(float InLevel = 1.f) const;
	float GetCooldown(float InLevel = 1.f) const;

	//These getters and setters are used by Mayhem ASC to calculate actual ability level ups and are merely data holders on the ability class
	float GetCurrentXP() const { return CurrentXP; };
	float GetCurrentLevel() const { return CurrentLevel; };
	float GetMaxLevel() const { return MaxLevel; };
	float GetXPModifer() const { return XPModifier; };

	void AddToCurrentXP(int32 InXP);
	void AddToCurrentLevel(int32 InLevel);
	void AddToMaxLevel(int32 InLevel);
	void AddToXPModifier(float InModifier);

protected:

private:
	float CurrentXP = 0.f;
	float CurrentLevel = 1.f; // May want to have this return GetAbilityLevel() instead

	UPROPERTY(EditDefaultsOnly, Category = "Spell Info")
	float MaxLevel = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Info")
	float MaxLevelCap = 20.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Info")
	float XPModifier = 1.f;

};
