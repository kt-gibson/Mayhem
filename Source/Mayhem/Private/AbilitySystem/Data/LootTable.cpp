// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/LootTable.h"

void ULootTable::GetLootDraws(FMayhemLootTable& LootDraw)
{
    TArray<ELootType> LootTypes;
    GetRandomLootTypes(LootTypes);
    //AddRandomSpellLoot(LootDraw.SpellTable);
    //AddRandomEffectLoot(LootDraw.EffectTable);
    //AddRandomModifierLoot(LootDraw.ModifierTable);
    //AddRandomPerkLoot(LootDraw.PerkTable);

    //Now that the loot categories have been drawn, iterate through them and populate the relevant loot arrays.
    for (int32 i = 0; i < LootTypes.Num(); i++)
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
    }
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
    int32 LoopCount = 0;

    //Make sure we're not drawing a bunch of duplicates
    if (SpellLoot.Num() == 0)
    {
        SpellLoot.Add(LootTable.SpellTable[RandomDraw]);
    }
    else
    {
        bool bDuplicateNotFound = true;
        while (bDuplicateNotFound)
        {
            checkf(LoopCount <= InfiniteLoopGuardCap, TEXT("Infinite loop detected when drawing spell loot!"));

            for (int32 i = 0; i < SpellLoot.Num(); i++)
            {
                if (SpellLoot[i].SpellTag.MatchesTagExact(LootTable.SpellTable[RandomDraw].SpellTag))
                {
                    RandomDraw = GetRandomLootIndex(NumSpells);
                }
                else
                {
                    SpellLoot.Add(LootTable.SpellTable[RandomDraw]);
                    bDuplicateNotFound = false;
                    break;
                }
            }
            LoopCount++;
        }
    }
}

void ULootTable::AddRandomPerkLoot(TArray<FPerkLootTable>& PerkLoot)
{
    int32 NumPerks = LootTable.PerkTable.Num();
    int32 RandomDraw = GetRandomLootIndex(NumPerks);
    int32 LoopCount = 0;

    //Make sure we're not drawing a bunch of duplicates
    if (PerkLoot.Num() == 0)
    {
        PerkLoot.Add(LootTable.PerkTable[RandomDraw]);
    }
    else
    {
        bool bDuplicateNotFound = true;
        while (bDuplicateNotFound)
        {
            checkf(LoopCount <= InfiniteLoopGuardCap, TEXT("Infinite loop detected when drawing spell loot!"));

            for (int32 i = 0; i < PerkLoot.Num(); i++)
            {
                if (PerkLoot[i].PerkTag.MatchesTagExact(LootTable.PerkTable[RandomDraw].PerkTag))
                {
                    RandomDraw = GetRandomLootIndex(NumPerks);
                }
                else
                {
                    PerkLoot.Add(LootTable.PerkTable[RandomDraw]);
                    bDuplicateNotFound = false;
                    break;
                }
            }
            LoopCount++;
        }
    }
}

void ULootTable::AddRandomEffectLoot(TArray<FEffectLootTable>& EffectLoot)
{
    int32 NumEffects = LootTable.EffectTable.Num();
    int32 RandomDraw = GetRandomLootIndex(NumEffects);
    int32 LoopCount = 0;

    //Make sure we're not drawing a bunch of duplicates
    if (EffectLoot.Num() == 0)
    {
        EffectLoot.Add(LootTable.EffectTable[RandomDraw]);
    }
    else
    {
        bool bDuplicateNotFound = true;
        while (bDuplicateNotFound)
        {
            checkf(LoopCount <= InfiniteLoopGuardCap, TEXT("Infinite loop detected when drawing spell loot!"));

            for (int32 i = 0; i < EffectLoot.Num(); i++)
            {
                if (EffectLoot[i].EffectTag.MatchesTagExact(LootTable.EffectTable[RandomDraw].EffectTag))
                {
                    RandomDraw = GetRandomLootIndex(NumEffects);
                }
                else
                {
                    EffectLoot.Add(LootTable.EffectTable[RandomDraw]);
                    bDuplicateNotFound = false;
                    break;
                }
            }
            LoopCount++;
        }
    }
}

void ULootTable::AddRandomModifierLoot(TArray<FModifiersLootTable>& ModifierLoot)
{
    int32 NumModifiers = LootTable.ModifierTable.Num();
    int32 RandomDraw = GetRandomLootIndex(NumModifiers);
    int32 LoopCount = 0;

    //Only add in duplicate validator when more than one modifier exists - also need to handle cases where they might have *everything*
    /*while (IsDuplicateModifierLoot(LootTable.ModifierTable[RandomDraw].ModifierTag, ModifierLoot))
    {
        //TODO: Add in code that will instead of crashing disable further attempts to add this loot type and will instead try adding other types. Basically reroll the loot category
        checkf(InfiniteLoopGuardCap > LoopCount, TEXT("Infinite loop detected when drawing modifier loot!"));

        RandomDraw = GetRandomLootIndex(NumModifiers);
        LoopCount++;
    }*/

    ModifierLoot.Add(LootTable.ModifierTable[RandomDraw]); //TODO: Add unique-ness validator. No EXACT duplicates desired!
}

int32 ULootTable::GetRandomLootIndex(int32 NumItems) const
{
    return FMath::RandRange(0, NumItems - 1);
}

bool ULootTable::IsDuplicateSpellLoot(const FGameplayTag& LootToAdd, const TArray<FSpellLootTable>& CurrentSpellLoot)
{
    for (int32 i = 0; i < CurrentSpellLoot.Num(); i++)
    {
        if (LootToAdd.MatchesTagExact(CurrentSpellLoot[i].SpellTag))
        {
            return true;
        }
    }
    return false;
}

bool ULootTable::IsDuplicatePerkLoot(const FGameplayTag& LootToAdd, const TArray<FPerkLootTable>& CurrentPerkLoot)
{
    for (int32 i = 0; i < CurrentPerkLoot.Num(); i++)
    {
        if (LootToAdd.MatchesTagExact(CurrentPerkLoot[i].PerkTag))
        {
            return true;
        }
    }
    return false;
}

bool ULootTable::IsDuplicateEffectLoot(const FGameplayTag& LootToAdd, const TArray<FEffectLootTable>& CurrentEffectLoot)
{
    for (int32 i = 0; i < CurrentEffectLoot.Num(); i++)
    {
        if (LootToAdd.MatchesTagExact(CurrentEffectLoot[i].EffectTag))
        {
            return true;
        }
    }
    return false;
}

bool ULootTable::IsDuplicateModifierLoot(const FGameplayTag& LootToAdd, const TArray<FModifiersLootTable>& CurrentModifierLoot)
{
    for (int32 i = 0; i < CurrentModifierLoot.Num(); i++)
    {
        if (LootToAdd.MatchesTagExact(CurrentModifierLoot[i].ModifierTag))
        {
            return true;
        }
    }
    return false;
}
