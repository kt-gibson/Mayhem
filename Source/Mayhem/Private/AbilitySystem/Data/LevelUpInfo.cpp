// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/LevelUpInfo.h"

//This function searches through the array of level up info structs and checks what level should be returned based on XP value provided
int32 ULevelUpInfo::FindLevelForXP(int32 XP) const
{
	int32 Level = 1;
	bool bSearching = true;
	while (bSearching)
	{
		//LevelUpInformation[1] = Level 1 info - LevelUpInformation[0] is a placeholder
		if (LevelUpInformation.Num() - 1 <= Level) return Level; // First index in array IS for no level so having two items in array corresponds to lvl 1

		if (XP >= LevelUpInformation[Level].LevelUpRequirement)
		{
			++Level;
		}
		else
		{
			bSearching = false;
		}
	}

	return Level;
}
