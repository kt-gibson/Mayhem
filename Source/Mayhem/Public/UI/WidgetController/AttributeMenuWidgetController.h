// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "AbilitySystem/Data/AttributeInfo.h" //Included here due to some weird edge case error where UE can't see that FMayhemAttributeInfo is declared.
#include "AttributeMenuWidgetController.generated.h"

/**
 *	UAttributeMenuWidgetController
 * 
 *	This class serves as the MVC controller for the attribute menu. It will broadcast a generic attribute delegate with tags, which the widgets will listen for
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAttributeInfoSignature, const FMayhemAttributeInfo&, Info);

UCLASS(BlueprintType, Blueprintable)
class MAYHEM_API UAttributeMenuWidgetController : public UMayhemWidgetController
{
	GENERATED_BODY()
	
public:
	virtual void BindCallbacksToDependencies() override;
	virtual void BroadcastInitialValues() override;

	UPROPERTY(BlueprintAssignable, Category="GAS|Attributes")
	FAttributeInfoSignature AttributeInfoDelegate;

protected:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAttributeInfo> AttributeInfo;

private:
	void BroadcastAttributeInfo(const FGameplayTag& AttributeTag, const FGameplayAttribute& Attribute) const;

};
