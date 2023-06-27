// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/OverlayWidgetController.h"
#include "AbilitySystem/MayhemAttributeSet.h"

void UOverlayWidgetController::BroadcastInitialValues()
{
	const UMayhemAttributeSet* MayhemAttributeSet = CastChecked<UMayhemAttributeSet>(AttributeSet);

	OnHealthChanged.Broadcast(MayhemAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(MayhemAttributeSet->GetMaxHealth());
}
