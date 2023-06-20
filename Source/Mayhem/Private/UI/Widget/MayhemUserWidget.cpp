// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widget/MayhemUserWidget.h"

//The purpose of this function is to initialize the WidgetController variable and then call the WidgetControllerSet function
void UMayhemUserWidget::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}

//The purpose of this function is to retrieve any relevant data from the model
/*void UMayhemUserWidget::WidgetControllerSet()
{

}*/
