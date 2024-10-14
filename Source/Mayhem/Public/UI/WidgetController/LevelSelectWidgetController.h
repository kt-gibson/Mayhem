// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "LevelSelectWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FLevelDescription, FString, Title, FString, Description, int32, MapIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSendMapToActor, UWorld*, Map);
DECLARE_MULTICAST_DELEGATE(FOnReceiveInteractionSignature); //This delegate is meant for use in MayhemInteractionActor, which is eventually handled in BP in a custom manor.

USTRUCT(BlueprintType)
struct FLevelOptions
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UWorld> Map;

	UPROPERTY(EditDefaultsOnly)
	FString Title = TEXT("<Default></>");

	UPROPERTY(EditDefaultsOnly)
	FString Description = TEXT("<Default></>");
};

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class MAYHEM_API ULevelSelectWidgetController : public UMayhemWidgetController
{
	GENERATED_BODY()
	
	/*
	General logic flow:

	1. When widget spawns it will call broadcast initial values. Can try storing what it initially selects so even if player closes the menu
	the selection isn't redrawn
	2. When player makes their selection by clicking the card and then confirm, the relevant map data will be passed to the map actor to load the level
	3. Will likely need to broadcast another delegate to the portal actor so that it enables collision and loads the correct level

	*/

public:
	virtual void BroadcastInitialValues() override;

	UFUNCTION(BlueprintCallable)
	void HandleLevelSelection(int32 LevelSelectIndex);

	UPROPERTY(BlueprintAssignable)
	FLevelDescription LevelDescriptionDelegate;

	FSendMapToActor SendMapToActorDelegate;

	FOnReceiveInteractionSignature ReceiveInteractionDelegate;

	UPROPERTY(EditDefaultsOnly)
	TArray<FLevelOptions> LevelOptions;

private:
	TArray<int32> StoredIndices;

};
