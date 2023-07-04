// Fill out your copyright notice in the Description page of Project Settings.


#include "MayhemGameplayTags.h"
#include "GameplayTagsManager.h"

FMayhemGameplayTags FMayhemGameplayTags::GameplayTags; //This explicitly declares the variable outlined in the header file

void FMayhemGameplayTags::InitializeNativeGameplayTags()
{
	//Core Attribute Tags (Health, Resource)
	GameplayTags.Attributes_Core_MaxHealth = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Core.MaxHealth"),
		FString("Maximum health value"));
	GameplayTags.Attributes_Core_MaxChaos = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Core.MaxChaos"),
		FString("Maximum chaos value"));
	GameplayTags.Attributes_Core_Health = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Core.Health"),
		FString("Current health value"));
	GameplayTags.Attributes_Core_Chaos = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Core.Chaos"),
		FString("Current chaos value"));

	//Secondary Attribute Tags (Resistances, critical hits, etc)
	GameplayTags.Attributes_Secondary_FireResist = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.FireResist"),
		FString("Reduces fire based damage.")); //Retrieve the gameplay tags manager to add any desired tags

	//Input Tags
	GameplayTags.InputTag_RMB = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.RMB"),
		FString("Tag for right mouse button"));

	//Damage Tags
	GameplayTags.Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage"),
		FString("Damage"));

	GameplayTags.Effects_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effects.HitReact"),
		FString("Tag granted when Hit Reacting"));
}
