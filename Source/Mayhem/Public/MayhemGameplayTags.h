// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

/**
 *	MayhemGameplayTags
 * 
 *	This class serves as a singleton to store native gameplay tags
 */

struct FMayhemGameplayTags
{
public:
	static const FMayhemGameplayTags& Get() { return GameplayTags; } //Static function returns static variable, enforcing singleton pattern since only one static item can exist
	static void InitializeNativeGameplayTags();

	//Core Attributes
	FGameplayTag Attributes_Core_Health;
	FGameplayTag Attributes_Core_MaxHealth;
	FGameplayTag Attributes_Core_Chaos;
	FGameplayTag Attributes_Core_MaxChaos;

	//Secondary Attributes

	FGameplayTag Attributes_Secondary_FireResist;
	
	//Input Attributes
	FGameplayTag InputTag_RMB;

	FGameplayTag Damage;

	FGameplayTag Effects_HitReact;

	//TODO: Might need to include my event based tags in the CPP as well if I need to do more advanced animation logic

protected:


private:
	static FMayhemGameplayTags GameplayTags;

};
