// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "AbilitySystem/Data/LootTable.h"
#include "LootMenuWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(FLootItemSignature, FGameplayTag, LootTypeTag, FGameplayTag, ItemTypeTag, FString, ItemTitle, FString, ItemDescription, int32, ItemIndex);

/*USTRUCT()
struct FPerkData
{
	GENERATED_BODY()

	FGameplayTag PerkTag;

	int32 PerkLevel;
};

USTRUCT()
struct FEffectData
{
	GENERATED_BODY()

	FGameplayTag EffectTag;

	TSubclassOf<UGameplayEffect> LootEffect;

	float EffectMagnitude;
};

USTRUCT()
struct FModifierData
{
	GENERATED_BODY()

	FGameplayTag ModifierTag;

	float ModifierMagnitude;
};*/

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

	UFUNCTION(BlueprintCallable)
	void HandleLootSelection(const FGameplayTag& LootTypeTag, int32 ItemIndex /*const FGameplayTag& ItemTypeTag*/);

	UPROPERTY(BlueprintAssignable)
	FLootItemSignature LootItemDelegate;

private:
	FMayhemLootTable LocalLootTable;
	//TArray<FPerkData> PerkDataArray;
	//TArray<FEffectData> EffectDataArray;
	//TArray<FModifierData> ModifierDataArray;

	void BroadcastSpellLoot();
	void BroadcastPerkLoot();
	void BroadcastEffectLoot();
	void BroadcastModifierLoot();

	void HandleSpellLootSelection(int32 ItemIndex);
	void HandlePerkLootSelection(int32 ItemIndex);
	void HandleEffectLootSelection(int32 ItemIndex);
	void HandleModifierLootSelection(int32 ItemIndex);

	void DeterminePerkLootQuality(int32 Index);
	void DetermineEffectLootQuality(int32 Index);
	void DetermineModifierLootQuality(int32 Index);

};
