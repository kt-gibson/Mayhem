// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/MayhemWidgetController.h"

void UMayhemWidgetController::SetWidgetControllerParams(const FWidgetControllerParams& WCParams)
{
	PlayerState = WCParams.PlayerState;
	AbilitySystemComponent = WCParams.AbilitySystemComponent;
	AttributeSet = WCParams.AttributeSet;
}

//Note - left empty as child classes will override
void UMayhemWidgetController::BroadcastInitialValues()
{

}

//Note - left empty as child classes will override
void UMayhemWidgetController::BindCallbacksToDependencies()
{

}
