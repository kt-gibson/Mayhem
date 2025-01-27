// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "AbilitySystem/Data/CardData.h"
#include "LevelSelectWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FLevelDescription, FString, Title, FString, Description, int32, MapIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSendMapToActor, FString, MapName);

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

	UPROPERTY(BlueprintAssignable)
	FLevelDescription LevelDescriptionDelegate;

	FSendMapToActor SendMapToActorDelegate;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<ULevelSelectInfo> LevelSelectInfo;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCardData> CardData;

private:
	TArray<int32> StoredIndices;

};
