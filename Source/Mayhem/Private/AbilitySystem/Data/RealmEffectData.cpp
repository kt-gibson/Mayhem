// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/RealmEffectData.h"
#include "GameplayEffect.h"

TSubclassOf<UGameplayEffect> URealmEffectData::GetRealmGameplayEffectFromTag(FGameplayTag& RealmTag)
{
	for (int32 i = 0; i < RealmEffectMappings.Num(); i++)
	{
		if (RealmEffectMappings[i].RealmEffectTag.MatchesTagExact(RealmTag))
		{
			return RealmEffectMappings[i].RealmGameplayEffect;
		}
	}
	
	return nullptr;
}
