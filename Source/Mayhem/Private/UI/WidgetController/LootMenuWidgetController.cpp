// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/LootMenuWidgetController.h"
#include "Player/MayhemPlayerState.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "MayhemGameplayTags.h"
#include "ScalableFloat.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Mayhem/Mayhem.h"

//This function is called by the loot widget and will result in three delegates being broadcast after loot draws are performed on ULootTable class
void ULootMenuWidgetController::GetRandomLootDraw()
{
	//1. Clear out the member struct that contains all the loot information on each draw request.
	LocalLootTable = FMayhemLootTable{}; //Consider just emptying out arrays
	PerkDataArray.Empty();
	EffectDataArray.Empty();
	ModifierDataArray.Empty();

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
		DeterminePerkLootQuality(i);
		LootItemDelegate.Broadcast(LocalLootTable.PerkTable[i].LootTypeTag, LocalLootTable.PerkTable[i].PerkTag, LocalLootTable.PerkTable[i].Title, LocalLootTable.PerkTable[i].Description);
	}
}

void ULootMenuWidgetController::BroadcastEffectLoot()
{
	for (int32 i = 0; i < LocalLootTable.EffectTable.Num(); i++)
	{
		//TODO: Perform the necessary massaging to determine the final loot tier and exact range value rolled when pushing to UI. Store the result to local struct
		//This struct will then be used to apply the gameplay effect
		DetermineEffectLootQuality(i);
		LootItemDelegate.Broadcast(LocalLootTable.EffectTable[i].LootTypeTag, LocalLootTable.EffectTable[i].EffectTag, LocalLootTable.EffectTable[i].Title, LocalLootTable.EffectTable[i].Description);
	}
}

void ULootMenuWidgetController::BroadcastModifierLoot()
{
	for (int32 i = 0; i < LocalLootTable.ModifierTable.Num(); i++)
	{
		DetermineModifierLootQuality(i);
		LootItemDelegate.Broadcast(LocalLootTable.ModifierTable[i].LootTypeTag, LocalLootTable.ModifierTable[i].ModifierTag, LocalLootTable.ModifierTable[i].Title, LocalLootTable.ModifierTable[i].Description);
	}
}

void ULootMenuWidgetController::HandleSpellLootSelection(const FGameplayTag& LootTag)
{
	//Find the spell by tag and grant it to the player (or level it up in some way - do this later)
	for (int32 i = 0; i < LocalLootTable.SpellTable.Num(); i++)
	{
		if (LocalLootTable.SpellTable[i].SpellTag.MatchesTagExact(LootTag)) //Note: There may be an edge case where there are two items of same tag and this gets the wrong one
		{
			//Found the item, grant the ability and exit
			/*
				General logic for giving an ability:
				1. Use give ability to actually grant the ability
				2. Give it the unlocked tag
				3. broadcast this to the relevant widgets in spell menu - basically find the next Status_None tagged spell widget and update that one to now hold the spell
			*/
			if (GetMayhemASC()->HasAbility(LocalLootTable.SpellTable[i].SpellTag))
				GetMayhemASC()->AddToMaxLevelCap(LocalLootTable.SpellTable[i].SpellTag, 1.f); //Hard coding 1 level for now. Will need to refactor spell loot quality, which will have level granted
			else
				GetMayhemASC()->GrantNewAbility(LocalLootTable.SpellTable[i].Spell, LocalLootTable.SpellTable[i].SpellTag);
			return;
		}
	}
}

void ULootMenuWidgetController::HandlePerkLootSelection(const FGameplayTag& LootTag)
{
	//Find the perk by tag and grant it to the player (or level it up in some way - do this later)
	//Perks can have 3 levels (1 = common, 2 = rare, 3 = legendary)
	for (int32 i = 0; i < PerkDataArray.Num(); i++)
	{
		if (PerkDataArray[i].PerkTag.MatchesTagExact(LootTag)) //Note: There may be an edge case where there are two items of same tag and this gets the wrong one
		{
			//TODO: Will need to check if player has this perk already. If so it needs to be upgraded
			GetMayhemASC()->GrantNewPerk(LocalLootTable.PerkTable[i].Perk, LocalLootTable.PerkTable[i].PerkTag);
			return;
		}
	}
}

void ULootMenuWidgetController::HandleEffectLootSelection(const FGameplayTag& LootTag)
{
	//Find the item in the struct array with matching LootTag and call ASC function to apply it
	for (int32 i = 0; i < EffectDataArray.Num(); i++)
	{
		//Refactor delegate broadcast to include the actual index so that it can be sent back instead of tag matching
		if (EffectDataArray[i].EffectTag.MatchesTagExact(LootTag)) //Note: There may be an edge case where there are two items of same tag and this gets the wrong one
		{
			UMayhemAbilitySystemBPLibrary::ApplyGameplayEffect(GetMayhemASC()->GetAvatarActor(),
				EffectDataArray[i].LootEffect,
				GetMayhemPS()->GetAbilitySystemComponent(),
				EffectDataArray[i].EffectTag,
				EffectDataArray[i].EffectMagnitude);
			return;
		}
	}
}

void ULootMenuWidgetController::HandleModifierLootSelection(const FGameplayTag& LootTag)
{
	//Find the modifier by tag and apply it to relevant assets
	for (int32 i = 0; i < ModifierDataArray.Num(); i++)
	{
		if (ModifierDataArray[i].ModifierTag.MatchesTagExact(LootTag)) //Note: There may be an edge case where there are two items of same tag and this gets the wrong one
		{
			//TODO: Determine what type of modifier this is and apply it by calling relevant function
			return;
		}
	}
}

void ULootMenuWidgetController::DeterminePerkLootQuality(int32 Index)
{
	FPerkData PerkData;
	PerkData.PerkTag = LocalLootTable.PerkTable[Index].PerkTag;
	const int32 Roll = FMath::RandRange(1, 100);

	if (Roll >= 1 && Roll <= 60)
	{
		//Common loot
		PerkData.PerkLevel = 1;
		LocalLootTable.EffectTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_COMMON);
	}
	else if (Roll >= 61 && Roll <= 85)
	{
		//Rare loot
		PerkData.PerkLevel = 2;
		LocalLootTable.EffectTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_RARE);
	}
	else if (Roll >= 86)
	{
		//Legendary loot
		PerkData.PerkLevel = 3;
		LocalLootTable.EffectTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_LEGENDARY);
	}

	PerkDataArray.Add(PerkData);
}

//This function determines the effect loot tier and the actual magnitude it applies when calling Mayhem ASC
void ULootMenuWidgetController::DetermineEffectLootQuality(int32 Index)
{
	FEffectData EffectData;
	EffectData.EffectTag = LocalLootTable.EffectTable[Index].EffectTag;
	EffectData.LootEffect = LocalLootTable.EffectTable[Index].Effect;

	//LocalLootTable.EffectTable[Index].LootTiers;
	//1. Get a random int between 1-100 to determine quality (what curve to pick)
	const int32 Roll = FMath::RandRange(1, 100);
	FName RowName;

	//Note: $T == Title replace str, $D == Description replace str. These will be used to modify the loot tier in title and the loot range in description
	if (Roll >= 1 && Roll <= 60)
	{
		//Common loot
		RowName = LOOT_TIER_ROW_COMMON;
		LocalLootTable.EffectTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_COMMON);
	}
	else if (Roll >= 61 && Roll <= 85)
	{
		//Rare loot
		RowName = LOOT_TIER_ROW_RARE;
		LocalLootTable.EffectTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_RARE);
	}
	else if (Roll >= 86)
	{
		//Legendary loot
		RowName = LOOT_TIER_ROW_LEGENDARY;
		LocalLootTable.EffectTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_LEGENDARY);
	}

	//2. Now that tier has been found, roll a random range inside that tier for final effect magnitude
	//Get the first and last curve row key handles to determine magnitude range
	FString ContextString;
	FKeyHandle FirstKeyHandle = LocalLootTable.EffectTable[Index].LootTiers.Curve.CurveTable->FindCurve(RowName, ContextString)->GetFirstKeyHandle();
	FKeyHandle LastKeyHandle = LocalLootTable.EffectTable[Index].LootTiers.Curve.CurveTable->FindCurve(RowName, ContextString)->GetLastKeyHandle();

	//Get first and last magnitudes
	int32 FirstMagnitude = LocalLootTable.EffectTable[Index].LootTiers.Curve.CurveTable->FindCurve(RowName, ContextString)->GetKeyValue(FirstKeyHandle);
	int32 LastMagnitude = LocalLootTable.EffectTable[Index].LootTiers.Curve.CurveTable->FindCurve(RowName, ContextString)->GetKeyValue(LastKeyHandle);

	//Roll final result and update description accordingly
	EffectData.EffectMagnitude = FMath::RandRange(FirstMagnitude, LastMagnitude);
	LocalLootTable.EffectTable[Index].Description.ReplaceInline(TEXT("$D"), *FString::Printf(TEXT("%.0f"), EffectData.EffectMagnitude));

	EffectDataArray.Add(EffectData);
}

void ULootMenuWidgetController::DetermineModifierLootQuality(int32 Index)
{
	FModifierData ModifierData;
	ModifierData.ModifierTag = LocalLootTable.ModifierTable[Index].ModifierTag;
	
	//1. Get a random int between 1-100 to determine quality (what curve to pick)
	const int32 Roll = FMath::RandRange(1, 100);
	FName RowName;

	//Note: $T == Title replace str, $D == Description replace str. These will be used to modify the loot tier in title and the loot range in description
	if (Roll >= 1 && Roll <= 60)
	{
		//Common loot
		RowName = LOOT_TIER_ROW_COMMON;
		LocalLootTable.ModifierTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_COMMON);
	}
	else if (Roll >= 61 && Roll <= 85)
	{
		//Rare loot
		RowName = LOOT_TIER_ROW_RARE;
		LocalLootTable.ModifierTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_RARE);
	}
	else if (Roll >= 86)
	{
		//Legendary loot
		RowName = LOOT_TIER_ROW_LEGENDARY;
		LocalLootTable.ModifierTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_LEGENDARY);
	}
	//Get the first and last curve row key handles to determine magnitude range
	FString ContextString;
	FKeyHandle FirstKeyHandle = LocalLootTable.ModifierTable[Index].Modifier.Curve.CurveTable->FindCurve(RowName, ContextString)->GetFirstKeyHandle();
	FKeyHandle LastKeyHandle = LocalLootTable.ModifierTable[Index].Modifier.Curve.CurveTable->FindCurve(RowName, ContextString)->GetLastKeyHandle();

	//Get first and last magnitudes
	int32 FirstMagnitude = LocalLootTable.ModifierTable[Index].Modifier.Curve.CurveTable->FindCurve(RowName, ContextString)->GetKeyValue(FirstKeyHandle);
	int32 LastMagnitude = LocalLootTable.ModifierTable[Index].Modifier.Curve.CurveTable->FindCurve(RowName, ContextString)->GetKeyValue(LastKeyHandle);

	//Roll final result and update description accordingly
	ModifierData.ModifierMagnitude = FMath::RandRange(FirstMagnitude, LastMagnitude);
	LocalLootTable.ModifierTable[Index].Description.ReplaceInline(TEXT("$D"), *FString::Printf(TEXT("%.0f"), ModifierData.ModifierMagnitude));

	ModifierDataArray.Add(ModifierData);
}
