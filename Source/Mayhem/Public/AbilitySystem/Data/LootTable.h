// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ScalableFloat.h"
#include "GameplayTagContainer.h"
#include "MayhemGameplayTags.h"
#include "ScalableFloat.h"
#include "LootTable.generated.h"

class UGameplayAbility;
class UGameplayEffect;

//Use this enum as an indexer of the relevant loot item. Would be based off a switch statement
//Once a loot type is chosen it will just be a matter of picking an item out of the array
UENUM(BlueprintType)
enum class ELootType : uint8
{
	Spell,
	Perk,
	Effect,
	Modifier,
	Count //This entry is used as a quick hack to know the size of enum entries
};

/*
	FMayhemLootTable serves as a wrapper struct that contains the following differing loot items:
	1. Spells - These are gameplay abilities that are randomly granted. If a player doesn't have the ability they are given it. If they have the ability it upgrades their current version
		- This is mapped to Loot.Spells
	2. Perks - These are passive gameplay abilities wrapping some specific gameplay effect that drastically modifies their play style
		- This is mapped to Loot.Perks
	3. Effects - These are flat gameplay effects that modify character attributes (resistances, max health / chaos, etc)
		- This is mapped to Loot.Effects
	4. Modifiers - These are flat modifiers applied to some aspect of gameplay - (flat damage increase, spell level cap increase, etc)
		- This is mapped to Loot.Modifiers

	General concept is as such. When player interacts with Well of Chaos, three draws are done on this loot table from the array of Loot Tags. Some guarding will be done to prevent complete
	duplicates from occurring but getting 3 spell draws or 3 perk draws is possible. The loot tags serve as keys to dictate what struct needs to be accessed.

	Once a loot type is selected another draw is then done to get the specific item out of the table (Fire bolt, XP gain, etc)
*/
USTRUCT(BlueprintType)
struct FSpellLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag LootTypeTag = FMayhemGameplayTags::Get().Loot_Spell;

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag SpellTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> Spell;

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>$T");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Small>$D</>");

	int32 SpellLevel;
};

USTRUCT(BlueprintType)
struct FPerkLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag LootTypeTag = FMayhemGameplayTags::Get().Loot_Perk;

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag PerkTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> Perk;

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>$T");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Small>$D</>");

	int32 PerkLevel;
};

USTRUCT(BlueprintType)
struct FEffectLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag LootTypeTag = FMayhemGameplayTags::Get().Loot_Effect;

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag EffectTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> Effect;

	UPROPERTY(EditDefaultsOnly)
	FScalableFloat LootTiers; //Common, Rare, and Legendary curve tables for determining actualy gameplay effect magnitude

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>$T");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Small>$D</>");

	float EffectMagnitude;
};

USTRUCT(BlueprintType)
struct FModifiersLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag LootTypeTag = FMayhemGameplayTags::Get().Loot_Modifier;

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag ModifierTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly)
	FScalableFloat Modifier;

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Title></>$T");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Small>$D</>");

	float ModifierMagnitude;
};

USTRUCT(BlueprintType)
struct FMayhemLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TArray<FSpellLootTable> SpellTable = TArray<FSpellLootTable>();

	UPROPERTY(EditDefaultsOnly)
	TArray<FPerkLootTable> PerkTable = TArray<FPerkLootTable>();

	UPROPERTY(EditDefaultsOnly)
	TArray<FEffectLootTable> EffectTable = TArray<FEffectLootTable>();

	UPROPERTY(EditDefaultsOnly)
	TArray<FModifiersLootTable> ModifierTable = TArray<FModifiersLootTable>();
};

/**
 * 
 */
UCLASS()
class MAYHEM_API ULootTable : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	FMayhemLootTable LootTable;

	//TODO: Logic related to loot draws goes inside this class. It will only check and redraw exact duplicates. Duplicates of category will be ignored.
	//Caller will be the player state, which is called by widget controller.
	void GetLootDraws(FMayhemLootTable& LootDraw);

private:
	void GetRandomLootTypes(TArray<ELootType>& LootTypes);
	void AddRandomSpellLoot(TArray<FSpellLootTable>& SpellLoot);
	void AddRandomPerkLoot(TArray<FPerkLootTable>& PerkLoot);
	void AddRandomEffectLoot(TArray<FEffectLootTable>& EffectLoot);
	void AddRandomModifierLoot(TArray<FModifiersLootTable>& ModifierLoot);
	int32 GetRandomLootIndex(int32 NumItems) const;
	bool IsDuplicateSpellLoot(const FGameplayTag& LootToAdd, const TArray<FSpellLootTable>& CurrentSpellLoot);
	bool IsDuplicatePerkLoot(const FGameplayTag& LootToAdd, const TArray<FPerkLootTable>& CurrentPerkLoot);
	bool IsDuplicateEffectLoot(const FGameplayTag& LootToAdd, const TArray<FEffectLootTable>& CurrentEffectLoot);
	bool IsDuplicateModifierLoot(const FGameplayTag& LootToAdd, const TArray<FModifiersLootTable>& CurrentModifierLoot);

	int32 InfiniteLoopGuardCap = 50;

};
