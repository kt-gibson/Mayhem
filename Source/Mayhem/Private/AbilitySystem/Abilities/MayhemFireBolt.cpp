// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MayhemFireBolt.h"
#include "Mayhem/Public/MayhemGameplayTags.h"

FString UMayhemFireBolt::GetDescription(int32 Level)
{
	const int32 Damage = GetDamageByDamageType(Level, FMayhemGameplayTags::Get().Damage_Fire);
	const float Cost = FMath::Abs(GetCost(Level));
	const float Cooldown = GetCooldown(Level);
	if (Level == 1)
	{
		return FString::Printf(TEXT(
			"<Title>FIRE BOLT</>\n\n"
			"<Small>Level: </><Level>%d</>\n"
			"<Small>Cost: </><Cost>%.1f</>\n"
			"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"
			"<Default>Launches a bolt of fire, "
			"exploding on impact and dealing</>"
			"<Damage>%d</><Default> fire damage</>\n\n"
			),
			Level,
			Cost,
			Cooldown,
			Damage);
	}
	else
	{
		//Currently the same. Change if needed for future levels
		return FString::Printf(TEXT(
			"<Title>FIRE BOLT</>\n\n"
			"<Small>Level: </><Level>%d</>\n"
			"<Small>Cost: </><Cost>%.1f</>\n"
			"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"
			"<Default>Launches a bolt of fire, "
			"exploding on impact and dealing</>"
			"<Damage>%d</><Default> fire damage</>\n\n"
			),
			Level,
			Cost,
			Cooldown,
			Damage);
	}
}

FString UMayhemFireBolt::GetNextLevelDescription(int32 Level)
{
	const int32 Damage = GetDamageByDamageType(Level, FMayhemGameplayTags::Get().Damage_Fire);
	const float Cost = FMath::Abs(GetCost(Level));
	const float Cooldown = GetCooldown(Level);
	return FString::Printf(TEXT(
		"<Title>NEXT LEVEL:</>\n\n"
		"<Small>Level: </><Level>%d</>\n"
		"<Small>Cost: </><Cost>%.1f</>\n"
		"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"
		"<Default>Launches a bolt of fire, "
		"exploding on impact and dealing</>"
		"<Damage>%d</><Default> fire damage</>\n\n"
		),
		Level,
		Cost,
		Cooldown,
		Damage);
}
