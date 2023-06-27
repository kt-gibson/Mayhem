// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/OverlayWidgetController.h"
#include "AbilitySystem/MayhemAttributeSet.h"

void UOverlayWidgetController::BroadcastInitialValues()
{
	const UMayhemAttributeSet* MayhemAttributeSet = CastChecked<UMayhemAttributeSet>(AttributeSet);

	OnHealthChanged.Broadcast(MayhemAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(MayhemAttributeSet->GetMaxHealth());
	OnChaosChanged.Broadcast(MayhemAttributeSet->GetChaos());
	OnMaxChaosChanged.Broadcast(MayhemAttributeSet->GetMaxChaos());

}

void UOverlayWidgetController::BindCallbacksToDependencies()
{
	const UMayhemAttributeSet* MayhemAttributeSet = CastChecked<UMayhemAttributeSet>(AttributeSet);

	//Retrieve attribute delegates set up in the MayhemAttributeSet class and bind on change listeners here
	//Note - This delegate is NOT dynamic multicast so need to use AddUObject
	//Bind health changed attribute delegate
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MayhemAttributeSet->GetHealthAttribute()).AddUObject(this, &UOverlayWidgetController::HealthChanged);
	//Bind max health changed attribute delegate
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MayhemAttributeSet->GetMaxHealthAttribute()).AddUObject(this, &UOverlayWidgetController::MaxHealthChanged);
	//Bind chaos changed attribute delegate
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MayhemAttributeSet->GetChaosAttribute()).AddUObject(this, &UOverlayWidgetController::ChaosChanged);
	//Bind max chaos changed attribute delegate
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MayhemAttributeSet->GetMaxChaosAttribute()).AddUObject(this, &UOverlayWidgetController::MaxChaosChanged);
}

void UOverlayWidgetController::HealthChanged(const FOnAttributeChangeData& Data) const
{
	OnHealthChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::MaxHealthChanged(const FOnAttributeChangeData& Data) const
{
	OnMaxHealthChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::ChaosChanged(const FOnAttributeChangeData& Data) const
{
	OnChaosChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::MaxChaosChanged(const FOnAttributeChangeData& Data) const
{
	OnMaxChaosChanged.Broadcast(Data.NewValue);
}
