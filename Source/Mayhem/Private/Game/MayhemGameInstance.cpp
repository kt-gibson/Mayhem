// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/MayhemGameInstance.h"

void UMayhemGameInstance::SetRealmEffectTags(TArray<FGameplayTag> RealmTags)
{
	NextRealmLevelTags = RealmTags; //I think this should suffice but it might be a shallow copy that gets destroyed
}
