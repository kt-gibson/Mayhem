// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/AbilityInfo.h"
#include "Mayhem/MayhemLogChannels.h"

//This function will iterate through all tags in the AbilityInformation array and attempt to find and return the exact tag match
//If bLogNotFound is set to true and nothing is found it will log an error message
FMayhemAbilityInfo UAbilityInfo::FindAbilityInfoForTag(const FGameplayTag& AbilityTag, bool bLogNotFound) const
{
	for (const FMayhemAbilityInfo& Info : AbilityInformation)
	{
		if (Info.AbilityTag == AbilityTag)
		{
			return Info;
		}
	}

	if (bLogNotFound)
	{
		UE_LOG(LogMayhem, Error, TEXT("Can't find info for the AbilityTag [%s] on AbilityInfo [%s]"), *AbilityTag.ToString(), *GetNameSafe(this));
	}

	return FMayhemAbilityInfo();
}
