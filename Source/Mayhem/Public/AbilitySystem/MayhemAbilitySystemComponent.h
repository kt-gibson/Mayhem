// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "MayhemAbilitySystemComponent.generated.h"

/**
 *	UMayhemAbilitySystemComponent
 * 
 *	This class implements the ability system component for the project, allowing any character that interfaces with this to interact with GAS
 * 
 *	Main features:
 *		- Handles input binding that will invoke delegate calls to apply / activate a specific ability
 *		- Assists character classes in giving abilities to a specific character based on blueprint definition
 * 
 */
UCLASS()
class MAYHEM_API UMayhemAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	void AbilityActorInfoSet();

	void AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbilities);

	void AbilityInputTagHeld(const FGameplayTag& InputTag);
	void AbilityInputTagReleased(const FGameplayTag& InputTag);
	
protected:
	void EffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle);
};
