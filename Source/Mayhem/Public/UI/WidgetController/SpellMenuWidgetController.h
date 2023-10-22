// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "SpellMenuWidgetController.generated.h"

/**
 *	USpellMenuWidgetController
 * 
 *	This class serves as the widget controller for the spell menu. It is responsible for broadcasting initial values and any updates to the relevant spell menu widgets
 */
UCLASS(BlueprintType, Blueprintable)
class MAYHEM_API USpellMenuWidgetController : public UMayhemWidgetController
{
	GENERATED_BODY()
	
public:
	virtual void BroadcastInitialValues() override;
	virtual void BindCallbacksToDependencies() override;

	UPROPERTY(BlueprintAssignable)
	FOnPlayerStatChangedSignature SpellPointsChanged;

};
