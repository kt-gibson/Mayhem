// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/MayhemHUD.h"
#include "UI/Widget/MayhemUserWidget.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "UI/WidgetController/SpellMenuWidgetController.h"
#include "UI/WidgetController/LootMenuWidgetController.h"
#include "UI/WidgetController/LevelSelectWidgetController.h"

//Purpose of this function is to either return the overlay widget controller if it's set, or initialize it if it's null
//This is basically a singleton, meaning that only one overlay controller can exist
UOverlayWidgetController* AMayhemHUD::GetOverlayWidgetController(const FWidgetControllerParams& WCParams)
{
	if (OverlayWidgetController == nullptr)
	{
		OverlayWidgetController = NewObject<UOverlayWidgetController>(this, OverlayWidgetControllerClass);
		OverlayWidgetController->SetWidgetControllerParams(WCParams);

		//Now that the controller params are set it's safe to bind the callbacks
		OverlayWidgetController->BindCallbacksToDependencies();
	}
	return OverlayWidgetController;
}

UAttributeMenuWidgetController* AMayhemHUD::GetAttributeMenuWidgetController(const FWidgetControllerParams& WCParams)
{
	if (AttributeMenuWidgetController == nullptr)
	{
		AttributeMenuWidgetController = NewObject<UAttributeMenuWidgetController>(this, AttributeMenuWidgetControllerClass);
		AttributeMenuWidgetController->SetWidgetControllerParams(WCParams);
		AttributeMenuWidgetController->BindCallbacksToDependencies();
	}
	return AttributeMenuWidgetController;
}

USpellMenuWidgetController* AMayhemHUD::GetSpellMenuWidgetController(const FWidgetControllerParams& WCParams)
{
	if (SpellMenuWidgetController == nullptr)
	{
		SpellMenuWidgetController = NewObject<USpellMenuWidgetController>(this, SpellMenuWidgetControllerClass);
		SpellMenuWidgetController->SetWidgetControllerParams(WCParams);
		SpellMenuWidgetController->BindCallbacksToDependencies();
	}
	return SpellMenuWidgetController;
}

ULootMenuWidgetController* AMayhemHUD::GetLootMenuWidgetController(const FWidgetControllerParams& WCParams)
{

	if (LootMenuWidgetController == nullptr)
	{
		LootMenuWidgetController = NewObject<ULootMenuWidgetController>(this, LootMenuWidgetControllerClass);
		LootMenuWidgetController->SetWidgetControllerParams(WCParams);
		LootMenuWidgetController->BindCallbacksToDependencies();
	}
	return LootMenuWidgetController;
}

ULevelSelectWidgetController* AMayhemHUD::GetLevelSelectWidgetController(const FWidgetControllerParams& WCParams)
{
	if (LevelSelectWidgetController == nullptr)
	{
		LevelSelectWidgetController = NewObject<ULevelSelectWidgetController>(this, LevelSelectWidgetControllerClass);
		LevelSelectWidgetController->SetWidgetControllerParams(WCParams);
		LevelSelectWidgetController->BindCallbacksToDependencies();
	}
	return LevelSelectWidgetController;
}

//Purpose of this function is to construct the overlay, the widget controller, and sets all the relevant HUD controllers to link up MVC
//This will be called in InitAbilityActorInfo in the FireMage (Name might change) class
void AMayhemHUD::InitOverlay(APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	checkf(OverlayWidgetClass, TEXT("Overlay Widget Class uninitialized, please fill out BP_MayhemHUD")); //checkf displays a custom text message when crashing
	checkf(OverlayWidgetControllerClass, TEXT("Overlay Widget Controller Class uninitialized, please fill out BP_MayhemHUD"));

	UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), OverlayWidgetClass);
	OverlayWidget = Cast<UMayhemUserWidget>(Widget); //Cast the new widget to our overlay widget

	const FWidgetControllerParams WidgetControllerParams(PS, ASC, AS); //Contstruct the widget controller params struct
	UOverlayWidgetController* WidgetController = GetOverlayWidgetController(WidgetControllerParams); // Build the overlay widget controller if it doesn't already exist
	OverlayWidget->SetWidgetController(WidgetController); //Set the widget controller for OverlayWidget - Note: OverlayWidget knows its controller but the controller has no idea what Overlays might be subscribed

	//Once OverlayWidget has its controller set it can now broadcast initial values
	WidgetController->BroadcastInitialValues();

	Widget->AddToViewport();
}
