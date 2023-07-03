// Fill out your copyright notice in the Description page of Project Settings.


#include "MayhemGameplayTags.h"
#include "GameplayTagsManager.h"

FMayhemGameplayTags FMayhemGameplayTags::GameplayTags; //This explicitly declares the variable outlined in the header file

void FMayhemGameplayTags::InitializeNativeGameplayTags()
{
	GameplayTags.Attributes_Secondary_FireResist = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.FireResist"), FString("Reduces fire based damage.")); //Retrieve the gameplay tags manager to add any desired tags
}
