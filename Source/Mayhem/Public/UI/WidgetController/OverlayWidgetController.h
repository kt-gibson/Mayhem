// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "OverlayWidgetController.generated.h"

//Dynamic multicast delegates used for initializing / updating widgets - Dynamic so blueprints can assign events - Multicast so multiple blueprints can bind
//Delegate for updating health
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChangedSignature, float, NewHealth);
//Delegate for updating max health
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMaxHealthChangedSignature, float, NewMaxHealth);
//Delegate for updating chaos
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChaosChangedSignature, float, NewChaos); //Note - Consider renaming Chaos to something more generic as character classes get extended
//Delegate for updating max chaos
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMaxChaosChangedSignature, float, NewMaxChaos);

/**
 *	UOverlayWidgetController
 * 
 *	This class will handle broadcasting initial values and updates to the overlay / UI / HUD
 */
UCLASS(BlueprintType, Blueprintable)
class MAYHEM_API UOverlayWidgetController : public UMayhemWidgetController
{
	GENERATED_BODY()
	
public:
	virtual void BroadcastInitialValues() override;
	virtual void BindCallbacksToDependencies() override;

	//Delegate variables
	UPROPERTY(BlueprintAssignable, Category="GAS|Attributes")
	FOnHealthChangedSignature OnHealthChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnMaxHealthChangedSignature OnMaxHealthChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnChaosChangedSignature OnChaosChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnMaxChaosChangedSignature OnMaxChaosChanged;

protected:
	void HealthChanged(const FOnAttributeChangeData& Data) const;
	void MaxHealthChanged(const FOnAttributeChangeData& Data) const;
	void ChaosChanged(const FOnAttributeChangeData& Data) const;
	void MaxChaosChanged(const FOnAttributeChangeData& Data) const;

};
