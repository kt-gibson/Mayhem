// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "MayhemUserWidget.generated.h"

//This ENUM is used specifically for returning AI actions in the level select flow.
//Could make this a subclassed set of items but it's only used in one area and subclassing is likely going to be a pain.
UENUM(BlueprintType)
enum class EAIActionDecision : uint8
{
	Draw_Card,
	Attack,
	End_Turn
};

//This STRUCT is used specifically for returning AI actions in the level select flow.
//Could make this a subclassed set of items but it's only used in one area and subclassing is likely going to be a pain.
USTRUCT(BlueprintType)
struct FAbstractCardData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FGameplayTag CardDataEffectTag = FGameplayTag();

	UPROPERTY(BlueprintReadWrite)
	int32 CardHealth = 0;

	UPROPERTY(BlueprintReadWrite)
	int32 CardDamage = 0;

	UPROPERTY(BlueprintReadWrite)
	int32 CardShield = 0;

	UPROPERTY(BlueprintReadWrite)
	bool bCanAttack = true;
};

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
