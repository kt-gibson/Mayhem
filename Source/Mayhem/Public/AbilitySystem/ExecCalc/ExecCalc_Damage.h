// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "ExecCalc_Damage.generated.h"

struct FMayhemGameplayTags;

/**
 * 
 */
UCLASS()
class MAYHEM_API UExecCalc_Damage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()

public:
	UExecCalc_Damage();
	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override; //Inherited from UGameplayEffectExecutionCalculation
	void DetermineDebuff(const FGameplayEffectSpec& Spec, const FGameplayEffectCustomExecutionParameters& ExecutionParams, FAggregatorEvaluateParameters& EvaluationParameters, 
		const TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition>& InTagsToDefs) const;

private:
	void ProcessIgniteDamageBonus(const float& InDamageBonus, float& InDamage) const;
	void ProcessIgniteSpreadChance(const float& InSpreadChance, const FGameplayEffectCustomExecutionParameters& ExecutionParams,
		const FMayhemGameplayTags& Tags) const;
	void ProcessOverpowerDetonate(const float& InDamage, const float& InTargetHealth, const FGameplayEffectCustomExecutionParameters& ExecutionParams,
		const FGameplayTag& Tag) const;
	void ProcessSoulHarvest(const float& InDamage, const float& InTargetHealth, const float& InTargetMaxHealth,
		const FGameplayEffectCustomExecutionParameters& ExecutionParams, UAbilitySystemComponent* ASC, const FGameplayTag& AbilityTag) const;
};
