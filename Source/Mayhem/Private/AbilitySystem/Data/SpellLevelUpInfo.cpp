// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/SpellLevelUpInfo.h"

int32 USpellLevelUpInfo::FindXPForLevel(FGameplayTag KeyTag, int32 Level) const
{
	int32 XP = SpellLevelUpInfoMap.Find(KeyTag)->XPCurveTable.GetValueAtLevel(Level);

	return XP;
}

bool USpellLevelUpInfo::IsValidLevel(FGameplayTag KeyTag, int32 Level) const
{
	FString ContextString;
	int32 MaxLevel = SpellLevelUpInfoMap.Find(KeyTag)->XPCurveTable.Curve.GetRichCurve(ContextString)->GetLastKey().Time;
	bool bIsValidLevel = MaxLevel >= Level;
	return bIsValidLevel;
}
