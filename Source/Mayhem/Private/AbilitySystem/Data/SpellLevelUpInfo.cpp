// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/SpellLevelUpInfo.h"

int32 USpellLevelUpInfo::FindXPForLevel(FGameplayTag KeyTag, int32 Level) const
{
	int32 XP = SpellLevelUpInfoMap.Find(KeyTag)->XPCurveTable.GetValueAtLevel(Level);

	return XP;
}
