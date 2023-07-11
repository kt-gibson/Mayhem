// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MayhemAbilitySystemGlobals.h"
#include "MayhemAbilityTypes.h"

//Allocate a new effect context of Mayhem type rather than basic GAS type
FGameplayEffectContext* UMayhemAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	return new FMayhemGameplayEffectContext();
}
