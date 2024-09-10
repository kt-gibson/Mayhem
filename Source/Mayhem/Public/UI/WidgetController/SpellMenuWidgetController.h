// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "GameplayTagContainer.h"
#include "MayhemGameplayTags.h"
#include "SpellMenuWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FSpellGlobeSelectedSignature, bool, bSpendPointsButtonEnabled, bool, bEquipButtonEnabled, FString, DescriptionString, FString, NextLevelDescriptionString);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWaitForEquipSelectionSignature, const FGameplayTag&, AbilityType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSpellGlobeReassignedSignature, const FGameplayTag&, AbilityTag);

struct FSelectedAbility //Used to track an ability selected in UI and its status. This is resolving an edge case where player levels up having UI open and a spell selected
{
	FGameplayTag Ability = FGameplayTag();
	FGameplayTag Status = FGameplayTag();
};//remove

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

	UPROPERTY(BlueprintAssignable)
	FSpellGlobeSelectedSignature SpellGlobeSelectedDelegate;//remove

	UPROPERTY(BlueprintAssignable)
	FWaitForEquipSelectionSignature WaitForEquipDelegate;//remove

	UPROPERTY(BlueprintAssignable)
	FWaitForEquipSelectionSignature StopWaitingForEquipDelegate;//remove

	UPROPERTY(BlueprintAssignable)
	FSpellGlobeReassignedSignature SpellGlobeReassignedDelegate;

	/*UFUNCTION(BlueprintCallable)
	void SpellGlobeSelected(const FGameplayTag& AbilityTag);//remove

	UFUNCTION(BlueprintCallable)
	void SpendPointButtonPressed();//remove

	UFUNCTION(BlueprintCallable)
	void GlobeDeselect();//remove

	UFUNCTION(BlueprintCallable)
	void EquipButtonPressed();//remove
	
	UFUNCTION(BlueprintCallable)
	void SpellRowGlobePressed(const FGameplayTag& SlotTag, const FGameplayTag& AbilityType);//remove
	*/
	UFUNCTION(BlueprintCallable)
	void SpellDragDropEquip(const FGameplayTag& SlotTag, const FGameplayTag& AbilityTag);

	UFUNCTION(BlueprintCallable)
	void GetAbilityDescription(const FGameplayTag& AbilityTag, FString& OutTile, FString& OutDescription/*, FString& OutNextLevelDescription*/);

	void OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot);

private:
	//static void ShouldEnableButtons(const FGameplayTag& AbilityStatus, int32 SpellPoints, bool& bShouldEnableSpellPointsButton, bool& bShouldEnableEquipButton, bool bIsPassive = false);
	FSelectedAbility SelectedAbility = { FMayhemGameplayTags::Get().Abilities_None, FMayhemGameplayTags::Get().Abilities_Status_Locked };
	int32 CurrentSpellPoints = 0;
	//bool bWaitingForEquipSelection = false;
	//FGameplayTag SelectedSlot;

};
