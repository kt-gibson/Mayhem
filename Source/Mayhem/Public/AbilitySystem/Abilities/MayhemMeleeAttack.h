// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MayhemDamageGameplayAbility.h"
#include "MayhemAbilityTypes.h"
#include "MayhemMeleeAttack.generated.h"

class USoundBase;

/**
 * 
 */
UCLASS()
class MAYHEM_API UMayhemMeleeAttack : public UMayhemDamageGameplayAbility
{
	GENERATED_BODY()

	//TODO: Have this manage the toggling of collision and possibly have the on box overlap broadcast a delegate caught by this to apply damage. Seems better
public:
	UFUNCTION(BlueprintCallable)
	void HandleMeleeHit(AActor* OtherActor);

	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> FleshHit;
	
};
