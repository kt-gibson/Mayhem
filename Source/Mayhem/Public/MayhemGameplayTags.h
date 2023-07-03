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

	FGameplayTag Attributes_Secondary_FireResist;

protected:


private:
	static FMayhemGameplayTags GameplayTags;

};
