// Fill out your copyright notice in the Description page of Project Settings.
//Note: Tick implementation taken from: https://dev.epicgames.com/community/snippets/dvJ/unreal-engine-on-tick-ability-task

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "MayhemAbilityTask_Tick.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTickTaskDelegateSignature, float, DeltaTime);

/**
 *	UMayhemAbilityTask_Tick
 *	
 *	The purpose of this class is to serve as a base class for ticking functionality for use in certain gameplay abilities.
 *	Any extended functionality beyond needing to tick should be subclassed further.
 */
UCLASS()
class MAYHEM_API UMayhemAbilityTask_Tick : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FOnTickTaskDelegateSignature OnTick;

public:
	
	UMayhemAbilityTask_Tick(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "TRUE"))
	static UMayhemAbilityTask_Tick* AbilityTaskOnTick(UGameplayAbility* OwningAbility, FName TaskInstanceName);

	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;

private:
	float TaskDeltaTime;
	
};
