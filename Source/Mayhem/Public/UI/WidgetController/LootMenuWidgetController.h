// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "AbilitySystem/Data/LootTable.h"
#include "LootMenuWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FLootItemSignature, FGameplayTag, LootTypeTag, FGameplayTag, ItemTypeTag, FString, ItemTitle, FString, ItemDescription);

/**
 *	ULootMenuWidgetController
 *
 *	This class serves as the MVC controller for the loot menu. It will broadcast a generic loot delegate with tags, which the widgets will listen for
 */
UCLASS(BlueprintType, Blueprintable)
class MAYHEM_API ULootMenuWidgetController : public UMayhemWidgetController
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void GetRandomLootDraw();

	UPROPERTY(BlueprintAssignable)
	FLootItemSignature LootItemDelegate;

private:
	FMayhemLootTable LocalLootTable;

	void BroadcastSpellLoot();
	void BroadcastPerkLoot();
	void BroadcastEffectLoot();
	void BroadcastModifierLoot();

};
