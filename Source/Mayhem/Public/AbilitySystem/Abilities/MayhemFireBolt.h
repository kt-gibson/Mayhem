// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MayhemProjectileSpell.h"
#include "MayhemFireBolt.generated.h"

/**
 * 
 */
UCLASS()
class MAYHEM_API UMayhemFireBolt : public UMayhemProjectileSpell
{
	GENERATED_BODY()

public:
	virtual FString GetDescription(int32 Level) override;
	virtual FString GetNextLevelDescription(int32 Level) override;
	
};
