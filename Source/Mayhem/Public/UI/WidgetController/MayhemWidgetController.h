// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "MayhemWidgetController.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;

/**
 *	UMayhemWidgetController
 * 
 *	This class serves as the Controller portion of MVC design pattern. It will basically broadcast data to any relevant views that are listening to it
 *	MayhemUserWidget based classes will subscribe to this class
 */
UCLASS()
class MAYHEM_API UMayhemWidgetController : public UObject
{
	GENERATED_BODY()
	
protected:
	//Note - Currently project does NOT have a player controller. I baked in the controller elements into the player class. This may need to change as project progresses
	//TObjectPtr<APlayerController> PlayerController;
	UPROPERTY(BlueprintReadOnly, Category="WidgetController")
	TObjectPtr<APlayerState> PlayerState;
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UAttributeSet> AttributeSet;

};
