// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MayhemUserWidget.generated.h"

/**
 *	UMayhemUserWidget
 * 
 *	This class serves as the View portion of the MVC design pattern. It will interface with the MayhemWidgetController to receive data and update the view
 *	The widget controller will not know what widgets are interfacing with it
 * 
 */
UCLASS()
class MAYHEM_API UMayhemUserWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetWidgetController(UObject* InWidgetController);

	UFUNCTION(BlueprintCallable)
	void SetWidgetCenterScreenPosition();

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UObject> WidgetController; //Note - This is meant to be very generic. Adds versatility

protected:
	UFUNCTION(BlueprintImplementableEvent)
	void WidgetControllerSet(); //Whenever widget controller is set we'll call this to act as a 'begin play' of sorts


};
