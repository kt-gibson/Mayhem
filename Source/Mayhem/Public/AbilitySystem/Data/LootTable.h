// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ScalableFloat.h"
#include "GameplayTagContainer.h"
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
	FGameplayTag SpellTag;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> Spell;

	UPROPERTY(EditDefaultsOnly)
	FString Title;

	UPROPERTY(EditDefaultsOnly)
	FString Description;

	//TODO: Implement spell quality tiers (basically modifies damage, xp gain, w/e else I come up with)
};

USTRUCT(BlueprintType)
struct FPerkLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag PerkTag;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> Perk;

	UPROPERTY(EditDefaultsOnly)
	FString Title;

	UPROPERTY(EditDefaultsOnly)
	FString Description;

	//TODO: Implement perk quality tiers (basically modifies damage, xp gain, w/e else I come up with)
};

USTRUCT(BlueprintType)
struct FEffectLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag EffectTag;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> Effect;

	UPROPERTY(EditDefaultsOnly)
	FString Title;

	UPROPERTY(EditDefaultsOnly)
	FString Description;

	//TODO: Implement effect quality tiers (basically modifies damage, xp gain, w/e else I come up with)
};

USTRUCT(BlueprintType)
struct FModifiersLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag ModifierTag;

	UPROPERTY(EditDefaultsOnly)
	float Modifier;

	UPROPERTY(EditDefaultsOnly)
	FString Title;

	UPROPERTY(EditDefaultsOnly)
	FString Description;

	//TODO: Think out what possible modifier types there might be and update this struct as needed
};

USTRUCT(BlueprintType)
struct FMayhemLootTable
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TArray<FSpellLootTable> SpellTable;

	UPROPERTY(EditDefaultsOnly)
	TArray<FPerkLootTable> PerkTable;

	UPROPERTY(EditDefaultsOnly)
	TArray<FEffectLootTable> EffectTable;

	UPROPERTY(EditDefaultsOnly)
	TArray<FModifiersLootTable> ModifierTable;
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
	void GetLootDraws(TArray<FSpellLootTable>& SpellLoot, TArray<FPerkLootTable>& PerkLoot, TArray<FEffectLootTable>& EffectLoot, TArray<FModifiersLootTable>& ModifierLoot);

private:
	void GetRandomLootTypes(TArray<ELootType>& LootTypes);
	void AddRandomSpellLoot(TArray<FSpellLootTable>& SpellLoot);
	void AddRandomPerkLoot(TArray<FPerkLootTable>& PerkLoot);
	void AddRandomEffectLoot(TArray<FEffectLootTable>& EffectLoot);
	void AddRandomModifierLoot(TArray<FModifiersLootTable>& ModifierLoot);
	int32 GetRandomLootIndex(int32 NumItems) const;

};
