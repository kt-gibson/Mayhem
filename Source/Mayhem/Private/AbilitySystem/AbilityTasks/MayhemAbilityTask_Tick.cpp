// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AbilityTasks/MayhemAbilityTask_Tick.h"

UMayhemAbilityTask_Tick::UMayhemAbilityTask_Tick(const FObjectInitializer& ObjectInitializer)
{
	bTickingTask = true;
}

UMayhemAbilityTask_Tick* UMayhemAbilityTask_Tick::AbilityTaskOnTick(UGameplayAbility* OwningAbility, FName TaskInstanceName)
{
	UMayhemAbilityTask_Tick* MyObj = NewAbilityTask<UMayhemAbilityTask_Tick>(OwningAbility);
	return MyObj;
}

void UMayhemAbilityTask_Tick::Activate()
{
	Super::Activate();
}

void UMayhemAbilityTask_Tick::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		OnTick.Broadcast(DeltaTime);
	}
}
