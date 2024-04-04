// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "OverlayWidgetController.generated.h"

class UAbilityInfo;
class UMayhemAbilitySystemComponent;

//Dynamic multicast delegate used for initializing / updating widgets - Dynamic so blueprints can assign events - Multicast so multiple blueprints can bind

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributeChangedSignature, float, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLevelChangedSignature, int32, NewLevel, bool, bLevelUp);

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
	FOnAttributeChangedSignature OnHealthChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxHealthChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnChaosChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxChaosChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|XP")
	FOnAttributeChangedSignature OnXPPercentChangedDelegate;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Level")
	FOnLevelChangedSignature OnPlayerLevelChangedDelegate;

protected:
	//Legacy for info - this is the old delegate functions prior to using lambdas
	/*void HealthChanged(const FOnAttributeChangeData& Data) const;
	void MaxHealthChanged(const FOnAttributeChangeData& Data) const;
	void ChaosChanged(const FOnAttributeChangeData& Data) const;
	void MaxChaosChanged(const FOnAttributeChangeData& Data) const;*/

	//void OnInitializeStartupAbilities(UMayhemAbilitySystemComponent* InMayhemAbilitySystemComponent);

	void OnXPChanged(int32 NewXP);

	void OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot) const;

};
