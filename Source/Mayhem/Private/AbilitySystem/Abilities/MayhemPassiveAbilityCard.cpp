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
	PerkCardData.CardTitle = CardData.CardTitle;
	PerkCardData.CardDescription = CardData.CardDescription;
	PerkCardData.CardImage = CardData.CardImage;
	PerkCardData.CardBackgroundColor = CardData.CardBackgroundColor;
	PerkCardData.CardOwnerTag = CardData.CardOwnerTag;
	PerkCardData.CardTypeTag = CardData.CardTypeTag;
	PerkCardData.MaxHealth = CardData.MaxHealth;
	PerkCardData.Health = CardData.Health;
	PerkCardData.Damage = CardData.Damage;
}
