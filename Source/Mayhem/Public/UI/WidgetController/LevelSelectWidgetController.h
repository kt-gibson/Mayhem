// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "AbilitySystem/Data/CardData.h"
#include "GameplayTagContainer.h"
#include "UI/Widget/MayhemUserWidget.h"
#include "LevelSelectWidgetController.generated.h"

//class UMayhemUserWidget; //This doesn't break MVC per se, but is walking the line. Could move the struct/enum into Mayhem.h instead.

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FLevelDescription, FString, Title, FString, Description, int32, MapIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSendMapToActor, FString, MapName);
//Pending refactor - change this to use a struct stored on mayhemuserwidget so it can be broken. Does this break MVC?
//2025-03-11 - REMOVE THIS
DECLARE_DYNAMIC_MULTICAST_DELEGATE_EightParams(FCardData, FString, CardTitle, FString, CardDescription, FGameplayTag, CardOwnerTag, FGameplayTag, CardGameplayEffectTag,
	FGameplayTag, CardAttributeTag, int32, CardHealth, int32, CardDamage, bool, isPlayer);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSendCardData, FCardDisplayData, CardDisplayData);

class ULevelSelectInfo;

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class MAYHEM_API ULevelSelectWidgetController : public UMayhemWidgetController
{
	GENERATED_BODY()

public:
	virtual void BroadcastInitialValues() override;

	UFUNCTION(BlueprintCallable)
	void HandleLevelSelection(int32 LevelSelectIndex);

	UFUNCTION(BlueprintCallable)
	void GetPlayerHand();

	UFUNCTION(BlueprintCallable)
	void GetEnemyHand();

	UFUNCTION(BlueprintCallable)
	FAIDecision GetAIMoveDecision(const TArray<FAbstractCardData>& PlayerCardsInPlay,
		const TArray<FAbstractCardData>& AICardsInPlay, const TArray<FAbstractCardData>& AIHand);

	UFUNCTION(BlueprintCallable)
	void DestroyPerk(const FGameplayTag& PerkToDestroyTag);

	UFUNCTION(BlueprintCallable)
	void SaveRealmEffectTags(UPARAM(ref) TArray<FGameplayTag>& EffectTags);

	UFUNCTION(BlueprintCallable)
	void GetCardGlobeData(const FGameplayTag& AbilityTag, const FGameplayTag& EffectTag, FString& OutTitle,
		FString& OutDescription, UTexture2D*& OutIcon);

	UPROPERTY(BlueprintAssignable)
	FLevelDescription LevelDescriptionDelegate;

	FSendMapToActor SendMapToActorDelegate;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<ULevelSelectInfo> LevelSelectInfo;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCardData> CardData;

	UPROPERTY(BlueprintAssignable)
	FCardData CardDataDelegate;

	UPROPERTY(BlueprintAssignable)
	FSendCardData SendCardDataDelegate;

	UPROPERTY(EditDefaultsOnly)
	int32 MaxHandSize = 4;

	UPROPERTY(EditDefaultsOnly)
	int32 MaxEnemyHandSize = 4;

private:
	TArray<int32> StoredIndices;

	int32 GetAttackWeight(const TArray<FAbstractCardData>& PlayerCardsInPlay, const TArray<FAbstractCardData>& AICardsInPlay);
	int32 GetDrawCardWeight(const TArray<FAbstractCardData>& PlayerCardsInPlay,
		const TArray<FAbstractCardData>& AICardsInPlay, const TArray<FAbstractCardData>& AIHand);
	int32 GetOffensiveCardEffectWeight(const FGameplayTag& CardEffectTag);
	int32 GetPlayCardEffectWeight(const FGameplayTag& CardEffectTag);
};
