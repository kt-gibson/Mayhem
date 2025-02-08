// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widget/MayhemUserWidget.h"

//The purpose of this function is to initialize the WidgetController variable and then call the WidgetControllerSet function
void UMayhemUserWidget::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}

void UMayhemUserWidget::SetWidgetCenterScreenPosition()
{
	const FVector2D WidgetCenter = GetDesiredSize() * 0.5f;
	const FVector2D Alignment = FVector2D(0.5f, 0.5f);
	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	const FVector2D ViewportCenter = ViewportSize * 0.5f;

	SetAlignmentInViewport(Alignment);
	SetPositionInViewport(ViewportCenter - WidgetCenter);
}

//The purpose of this function is to retrieve any relevant data from the model
/*void UMayhemUserWidget::WidgetControllerSet()
{

}*/
