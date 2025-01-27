// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MayhemPassiveAbility.h"
#include "AbilitySystem/Data/CardData.h"
#include "MayhemPassiveAbilityCard.generated.h"

/**
 * 
 *	UMayhemPassiveAbilityCard
 * 
 *	This subclass of UMayhemPassiveAbility allows for storing individual card data on a passive for use with the TCG system on level selection.
 *	Essentially a perk serves as an in-game buff and a meta-game item to combat potential enemy buffs whenever a level is selected. When a passive ability card runs out of HP it is discarded
 *	and the ability (perk) is removed.
 */
UCLASS()
class MAYHEM_API UMayhemPassiveAbilityCard : public UMayhemPassiveAbility
{
	GENERATED_BODY()
	
public:
	bool TakeDamageAndCheckIfDead(int32 DamageAmount);
	void SetCardData(const FPackagedCardData& CardData);
	FPackagedCardData GetCardData() { return PerkCardData; }

private:
	FPackagedCardData PerkCardData; //Note - PerkCardData.CardTag dictates what possible card effect this will have. This is derived in TCG system
};
