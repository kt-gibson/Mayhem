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
	//PerkDataArray.Empty();
	//EffectDataArray.Empty();
	//ModifierDataArray.Empty();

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

void ULootMenuWidgetController::HandleLootSelection(const FGameplayTag& LootTypeTag, int32 ItemIndex /*const FGameplayTag& ItemTypeTag*/)
{
	//Determine the loot category and call the relevant function to handle processing
	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

	if (LootTypeTag.MatchesTagExact(GameplayTags.Loot_Spell))
	{
		HandleSpellLootSelection(ItemIndex);
	}

	if (LootTypeTag.MatchesTagExact(GameplayTags.Loot_Perk))
	{
		HandlePerkLootSelection(ItemIndex);
	}

	if (LootTypeTag.MatchesTagExact(GameplayTags.Loot_Effect))
	{
		HandleEffectLootSelection(ItemIndex);
	}

	if (LootTypeTag.MatchesTagExact(GameplayTags.Loot_Modifier))
	{
		HandleModifierLootSelection(ItemIndex);
	}
}

void ULootMenuWidgetController::BroadcastSpellLoot()
{
	for (int32 i = 0; i < LocalLootTable.SpellTable.Num(); i++)
	{
		LootItemDelegate.Broadcast(LocalLootTable.SpellTable[i].LootTypeTag, LocalLootTable.SpellTable[i].SpellTag, LocalLootTable.SpellTable[i].Title, LocalLootTable.SpellTable[i].Description, i);
	}
}

void ULootMenuWidgetController::BroadcastPerkLoot()
{
	for (int32 i = 0; i < LocalLootTable.PerkTable.Num(); i++)
	{
		DeterminePerkLootQuality(i);
		LootItemDelegate.Broadcast(LocalLootTable.PerkTable[i].LootTypeTag, LocalLootTable.PerkTable[i].PerkTag, LocalLootTable.PerkTable[i].Title, LocalLootTable.PerkTable[i].Description, i);
	}
}

void ULootMenuWidgetController::BroadcastEffectLoot()
{
	for (int32 i = 0; i < LocalLootTable.EffectTable.Num(); i++)
	{
		//TODO: Perform the necessary massaging to determine the final loot tier and exact range value rolled when pushing to UI. Store the result to local struct
		//This struct will then be used to apply the gameplay effect
		DetermineEffectLootQuality(i);
		LootItemDelegate.Broadcast(LocalLootTable.EffectTable[i].LootTypeTag, LocalLootTable.EffectTable[i].EffectTag, LocalLootTable.EffectTable[i].Title, LocalLootTable.EffectTable[i].Description, i);
	}
}

void ULootMenuWidgetController::BroadcastModifierLoot()
{
	for (int32 i = 0; i < LocalLootTable.ModifierTable.Num(); i++)
	{
		DetermineModifierLootQuality(i);
		LootItemDelegate.Broadcast(LocalLootTable.ModifierTable[i].LootTypeTag, LocalLootTable.ModifierTable[i].ModifierTag, LocalLootTable.ModifierTable[i].Title, LocalLootTable.ModifierTable[i].Description, i);
	}
}

void ULootMenuWidgetController::HandleSpellLootSelection(int32 ItemIndex)
{
	if (ItemIndex < LocalLootTable.SpellTable.Num())
	{
		if (GetMayhemASC()->HasAbility(LocalLootTable.SpellTable[ItemIndex].SpellTag))
			GetMayhemASC()->AddToMaxLevelCap(LocalLootTable.SpellTable[ItemIndex].SpellTag, 1.f); //Need to add level in parent struct
		else
			GetMayhemASC()->GrantNewAbility(LocalLootTable.SpellTable[ItemIndex].Spell, LocalLootTable.SpellTable[ItemIndex].SpellTag);
	}
}

void ULootMenuWidgetController::HandlePerkLootSelection(int32 ItemIndex)
{
	if (ItemIndex < LocalLootTable.PerkTable.Num())
	{
		if (GetMayhemASC()->HasAbility(LocalLootTable.PerkTable[ItemIndex].PerkTag))
			GetMayhemASC()->AddToMaxLevelCap(LocalLootTable.PerkTable[ItemIndex].PerkTag, 1.f); //Need to add level in parent struct
		else
			GetMayhemASC()->GrantNewPerk(LocalLootTable.PerkTable[ItemIndex].Perk, LocalLootTable.PerkTable[ItemIndex].PerkTag);
	}
}

//This one is broken at the moment. Need to add a modifier magnitude to the parent struct and have it populated in determine quality
void ULootMenuWidgetController::HandleEffectLootSelection(int32 ItemIndex)
{
	if (ItemIndex < LocalLootTable.EffectTable.Num())
	{
		UMayhemAbilitySystemBPLibrary::ApplyGameplayEffect(GetMayhemASC()->GetAvatarActor(),
			LocalLootTable.EffectTable[ItemIndex].Effect,
			GetMayhemPS()->GetAbilitySystemComponent(),
			LocalLootTable.EffectTable[ItemIndex].EffectTag,
			LocalLootTable.EffectTable[ItemIndex].EffectMagnitude);
	}
}

void ULootMenuWidgetController::HandleModifierLootSelection(int32 ItemIndex)
{
	if (ItemIndex < LocalLootTable.ModifierTable.Num())
	{
		const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

		//Determine the type of modifier and apply by relevant function call
		//Modifier is xp gain rate
		if (LocalLootTable.ModifierTable[ItemIndex].ModifierTag.MatchesTagExact(GameplayTags.Modifier_XP_Gain))
		{
			GetMayhemASC()->AddToXPModifiers(LocalLootTable.ModifierTable[ItemIndex].ModifierMagnitude);
		}

		//Modifier is raising level caps
		if (LocalLootTable.ModifierTable[ItemIndex].ModifierTag.MatchesTagExact(GameplayTags.Modifier_Level_Cap))
		{
			GetMayhemASC()->AddToMaxLevelCaps(LocalLootTable.ModifierTable[ItemIndex].ModifierMagnitude);
		}
	}
}

void ULootMenuWidgetController::DeterminePerkLootQuality(int32 Index)
{
	//FPerkData PerkData;
	//PerkData.PerkTag = LocalLootTable.PerkTable[Index].PerkTag;
	const int32 Roll = FMath::RandRange(1, 100);

	if (Roll >= 1 && Roll <= 60)
	{
		//Common loot
		//PerkData.PerkLevel = 1;
		LocalLootTable.PerkTable[Index].PerkLevel = 1;
		LocalLootTable.PerkTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_COMMON);
	}
	else if (Roll >= 61 && Roll <= 85)
	{
		//Rare loot
		//PerkData.PerkLevel = 2;
		LocalLootTable.PerkTable[Index].PerkLevel = 2;
		LocalLootTable.PerkTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_RARE);
	}
	else if (Roll >= 86)
	{
		//Legendary loot
		//PerkData.PerkLevel = 3;
		LocalLootTable.PerkTable[Index].PerkLevel = 3;
		LocalLootTable.PerkTable[Index].Title.ReplaceInline(TEXT("$T"), LOOT_TIER_TEXT_LEGENDARY);
	}

	//PerkDataArray.Add(PerkData);
}

//This function determines the effect loot tier and the actual magnitude it applies when calling Mayhem ASC
void ULootMenuWidgetController::DetermineEffectLootQuality(int32 Index)
{
	//FEffectData EffectData;
	//EffectData.EffectTag = LocalLootTable.EffectTable[Index].EffectTag;
	//EffectData.LootEffect = LocalLootTable.EffectTable[Index].Effect;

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
	//EffectData.EffectMagnitude = FMath::RandRange(FirstMagnitude, LastMagnitude);
	LocalLootTable.EffectTable[Index].EffectMagnitude = FMath::RandRange(FirstMagnitude, LastMagnitude);
	LocalLootTable.EffectTable[Index].Description.ReplaceInline(TEXT("$D"), *FString::Printf(TEXT("%.0f"), LocalLootTable.EffectTable[Index].EffectMagnitude));

	///EffectDataArray.Add(EffectData);
}

void ULootMenuWidgetController::DetermineModifierLootQuality(int32 Index)
{
	//FModifierData ModifierData;
	//ModifierData.ModifierTag = LocalLootTable.ModifierTable[Index].ModifierTag;
	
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
	LocalLootTable.ModifierTable[Index].ModifierMagnitude = FMath::RandRange(FirstMagnitude, LastMagnitude);
	LocalLootTable.ModifierTable[Index].Description.ReplaceInline(TEXT("$D"), *FString::Printf(TEXT("%.0f"), LocalLootTable.ModifierTable[Index].ModifierMagnitude));

	//ModifierDataArray.Add(ModifierData);
}
