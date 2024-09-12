// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/LootMenuWidgetController.h"
#include "Player/MayhemPlayerState.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "MayhemGameplayTags.h"

//This function is called by the loot widget and will result in three delegates being broadcast after loot draws are performed on ULootTable class
void ULootMenuWidgetController::GetRandomLootDraw()
{
	//1. Clear out the member struct that contains all the loot information on each draw request.
	LocalLootTable = FMayhemLootTable{}; //Consider just emptying out arrays

	//2. Perform the loot draws and populate this loot table.
	GetMayhemPS()->LootTable->GetLootDraws(LocalLootTable);

	//3. Handle delegate broadcasts for Spells, Perks, Effects, and Modifiers, if applicable.
	if (LocalLootTable.SpellTable.Num() > 0)
	{
		BroadcastSpellLoot();
	}

	if (LocalLootTable.PerkTable.Num() > 0)
	{
		BroadcastPerkLoot();
	}

	if (LocalLootTable.EffectTable.Num() > 0)
	{
		BroadcastEffectLoot();
	}

	if (LocalLootTable.ModifierTable.Num() > 0)
	{
		BroadcastModifierLoot();
	}
}

void ULootMenuWidgetController::HandleLootSelection(const FGameplayTag& LootTypeTag, const FGameplayTag& ItemTypeTag)
{
	//Determine the loot category and call the relevant function to handle processing
	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

	if (LootTypeTag.MatchesTagExact(GameplayTags.Loot_Spell))
	{
		HandleSpellLootSelection(ItemTypeTag);
	}

	if (LootTypeTag.MatchesTagExact(GameplayTags.Loot_Perk))
	{
		HandlePerkLootSelection(ItemTypeTag);
	}

	if (LootTypeTag.MatchesTagExact(GameplayTags.Loot_Effect))
	{
		HandleEffectLootSelection(ItemTypeTag);
	}

	if (LootTypeTag.MatchesTagExact(GameplayTags.Loot_Modifier))
	{
		HandleModifierLootSelection(ItemTypeTag);
	}
}

void ULootMenuWidgetController::BroadcastSpellLoot()
{
	for (int32 i = 0; i < LocalLootTable.SpellTable.Num(); i++)
	{
		LootItemDelegate.Broadcast(LocalLootTable.SpellTable[i].LootTypeTag, LocalLootTable.SpellTable[i].SpellTag, LocalLootTable.SpellTable[i].Title, LocalLootTable.SpellTable[i].Description);
	}
}

void ULootMenuWidgetController::BroadcastPerkLoot()
{
	for (int32 i = 0; i < LocalLootTable.PerkTable.Num(); i++)
	{
		LootItemDelegate.Broadcast(LocalLootTable.PerkTable[i].LootTypeTag, LocalLootTable.PerkTable[i].PerkTag, LocalLootTable.PerkTable[i].Title, LocalLootTable.PerkTable[i].Description);
	}
}

void ULootMenuWidgetController::BroadcastEffectLoot()
{
	for (int32 i = 0; i < LocalLootTable.EffectTable.Num(); i++)
	{
		LootItemDelegate.Broadcast(LocalLootTable.EffectTable[i].LootTypeTag, LocalLootTable.EffectTable[i].EffectTag, LocalLootTable.EffectTable[i].Title, LocalLootTable.EffectTable[i].Description);
	}
}

void ULootMenuWidgetController::BroadcastModifierLoot()
{
	for (int32 i = 0; i < LocalLootTable.ModifierTable.Num(); i++)
	{
		LootItemDelegate.Broadcast(LocalLootTable.ModifierTable[i].LootTypeTag, LocalLootTable.ModifierTable[i].ModifierTag, LocalLootTable.ModifierTable[i].Title, LocalLootTable.ModifierTable[i].Description);
	}
}

void ULootMenuWidgetController::HandleSpellLootSelection(const FGameplayTag& LootTag)
{
	//Find the spell by tag and grant it to the player (or level it up in some way - do this later)
	for (int32 i = 0; i < LocalLootTable.SpellTable.Num(); i++)
	{
		if (LocalLootTable.SpellTable[i].SpellTag.MatchesTagExact(LootTag))
		{
			//Found the item, grant the ability and exit
			/*
				General logic for giving an ability:
				1. Use give ability to actually grant the ability
				2. Give it the unlocked tag
				3. broadcast this to the relevant widgets in spell menu - basically find the next Status_None tagged spell widget and update that one to now hold the spell
			*/
			GetMayhemASC()->GrantNewAbility(LocalLootTable.SpellTable[i].Spell, LocalLootTable.SpellTable[i].SpellTag); //TODO: Grant different bonuses if player already has this spell
			return;
		}
	}
}

void ULootMenuWidgetController::HandlePerkLootSelection(const FGameplayTag& LootTag)
{
	//Find the perk by tag and grant it to the player (or level it up in some way - do this later)
}

void ULootMenuWidgetController::HandleEffectLootSelection(const FGameplayTag& LootTag)
{
	//Find the effect by tag and grant it to the player
	/*
		Loot options:
		1. Increase max health
		2. Increase max chaos
		3. Grant XP - this might not be from effect and can be handled differently
		4. Increase resistances
		5. Increase crit chance
		6. Increase crit damage
		7. Increase spell penetration

		Note - all of these should have rarity tiers with modifier ranges:
		Example: Health
		---------------

		Basic - Grant 3 - 5 max HP
		Rare - Grant 5 - 10 max HP
		Legendary - Grant 10 - 20 max HP

		How to handle the ranges? Set up a curve table for each tier and randomly draw a level from the curve?
		eg. Basic has 3 keys, with values 3,4,5 and we draw one random key from the set
		Would this mean I need three gameplay effects per tier?
		- Could be some advantage to that. Would make each tier data driven
		- Might be able to use a composite curve table to contain these. Would mean I have three curve tables in the composite
		and I would just do a random index draw to get the tier
		NOTE: Need to have some visualization (White = basic, Gold = rare, Purple/Orange = Legendary)
	*/
}

void ULootMenuWidgetController::HandleModifierLootSelection(const FGameplayTag& LootTag)
{
	//Find the modifier by tag and apply it to relevant assets
}
