// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MayhemPassiveAbilityCard.h"

bool UMayhemPassiveAbilityCard::TakeDamageAndCheckIfDead(int32 DamageAmount)
{
	PerkCardData.Health -= DamageAmount;

	if (PerkCardData.Health <= 0)
		return true; //True means the card is destroyed - discard the perk.

	return false;
}

void UMayhemPassiveAbilityCard::SetCardData(const FPackagedCardData& CardData)
{
	PerkCardData.Title = CardData.Title;
	PerkCardData.Description = CardData.Description;
	PerkCardData.CardOwnerTag = CardData.CardOwnerTag;
	PerkCardData.CardEffectTag = CardData.CardEffectTag;
	PerkCardData.MaxHealth = CardData.MaxHealth;
	PerkCardData.Health = CardData.Health;
	PerkCardData.Damage = CardData.Damage;
}
