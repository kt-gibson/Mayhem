// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "MayhemEnemy.generated.h"

/**
 * 
 */
UCLASS()
class MAYHEM_API AMayhemEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AMayhemEnemy();

protected:
	virtual void BeginPlay() override;
	virtual void InitAbilityActorInfo() override;
	
};
