// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

#define ECC_Projectile ECollisionChannel::ECC_GameTraceChannel1 //This is the custom collision channel for projectiles outlined in the project settings

//Loot tier display text constants
#define LOOT_TIER_ROW_COMMON TEXT("Common")
#define LOOT_TIER_TEXT_COMMON TEXT("\n<Title>(COMMON)</>")
#define LOOT_TIER_ROW_RARE TEXT("Rare")
#define LOOT_TIER_TEXT_RARE TEXT("\n<Title>(RARE)</>")
#define LOOT_TIER_ROW_LEGENDARY TEXT("Legendary")
#define LOOT_TIER_TEXT_LEGENDARY TEXT("\n<Title>(LEGENDARY)</>")