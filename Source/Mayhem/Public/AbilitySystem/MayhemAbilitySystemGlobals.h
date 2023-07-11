// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemGlobals.h"
#include "MayhemAbilitySystemGlobals.generated.h"

/**
 *	UMayhemAbilitySystemGlobals
 * 
 *	This subclass of UAbilitySystemGlobals houses relevant globals for use in Mayhem implementation of GAS. It will override the effect context to one that is defined in
 *	MayhemAbilityTypes, which extends the base effect context to include whatever desired parameters are needed (Critical hit, etc)
 */
UCLASS()
class MAYHEM_API UMayhemAbilitySystemGlobals : public UAbilitySystemGlobals
{
	GENERATED_BODY()

	virtual FGameplayEffectContext* AllocGameplayEffectContext() const override;
};
