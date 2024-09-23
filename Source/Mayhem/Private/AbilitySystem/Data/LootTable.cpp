// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/LootTable.h"

void ULootTable::GetLootDraws(FMayhemLootTable& LootDraw)
{
    TArray<ELootType> LootTypes;
    GetRandomLootTypes(LootTypes);
    AddRandomSpellLoot(LootDraw.SpellTable); //Note: remove this when block below is un-commented
    AddRandomEffectLoot(LootDraw.EffectTable);
    //AddRandomModifierLoot(LootDraw.ModifierTable);
    AddRandomPerkLoot(LootDraw.PerkTable);

    //Now that the loot categories have been drawn, iterate through them and populate the relevant loot arrays.
    /*for (int32 i = 0; i < LootTypes.Num(); i++)
    {
        switch (LootTypes[i])
        {
            case ELootType::Spell:
                AddRandomSpellLoot(LootDraw.SpellTable);
                break;
            case ELootType::Perk:
                AddRandomPerkLoot(LootDraw.PerkTable);
                break;
            case ELootType::Effect:
                AddRandomEffectLoot(LootDraw.EffectTable);
                break;
            case ELootType::Modifier:
                AddRandomModifierLoot(LootDraw.ModifierTable);
                break;
        }
    }*/
}

//This function generates an array of enums for use in picking what loot to distribute
void ULootTable::GetRandomLootTypes(TArray<ELootType>& LootTypes)
{
    int32 NumLootTypes = static_cast<int32>(ELootType::Count);
    for (int32 i = 0; i < 3; i++) //Currently hard coding 3 loot draws
    {
        ELootType Loot = static_cast<ELootType>(FMath::RandRange(0, NumLootTypes - 1));
        LootTypes.Add(Loot);
    }
}

void ULootTable::AddRandomSpellLoot(TArray<FSpellLootTable>& SpellLoot)
{
    int32 NumSpells = LootTable.SpellTable.Num();
    int32 RandomDraw = GetRandomLootIndex(NumSpells);
    SpellLoot.Add(LootTable.SpellTable[RandomDraw]); //TODO: Add unique-ness validator. No EXACT duplicates desired!
}

void ULootTable::AddRandomPerkLoot(TArray<FPerkLootTable>& PerkLoot)
{
    int32 NumPerks = LootTable.PerkTable.Num();
    int32 RandomDraw = GetRandomLootIndex(NumPerks);
    PerkLoot.Add(LootTable.PerkTable[RandomDraw]); //TODO: Add unique-ness validator. No EXACT duplicates desired!
}

void ULootTable::AddRandomEffectLoot(TArray<FEffectLootTable>& EffectLoot)
{
    int32 NumEffects = LootTable.EffectTable.Num();
    int32 RandomDraw = GetRandomLootIndex(NumEffects);
    EffectLoot.Add(LootTable.EffectTable[RandomDraw]); //TODO: Add unique-ness validator. No EXACT duplicates desired!
}

void ULootTable::AddRandomModifierLoot(TArray<FModifiersLootTable>& ModifierLoot)
{
    int32 NumModifiers = LootTable.ModifierTable.Num();
    int32 RandomDraw = GetRandomLootIndex(NumModifiers);
    ModifierLoot.Add(LootTable.ModifierTable[RandomDraw]); //TODO: Add unique-ness validator. No EXACT duplicates desired!
}

int32 ULootTable::GetRandomLootIndex(int32 NumItems) const
{
    return FMath::RandRange(0, NumItems - 1);
}
