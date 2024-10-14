// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/Data/AbilityInfo.h" //Included here because forward delcaring struct FMayhemAbilityInfo refuses to work.
#include "MayhemWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAbilityInfoSignature, const FMayhemAbilityInfo&, Info);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerStatChangedSignature, int32, NewValue);
DECLARE_MULTICAST_DELEGATE(FOnReceiveInteractionSignature); //This delegate is meant for use in MayhemInteractionActor, which is eventually handled in BP in a custom manor.

class UAbilitySystemComponent;
class UAttributeSet;
class AMayhemPlayerState;
class UMayhemAbilitySystemComponent;
class UMayhemAttributeSet;

//Purpose of this struct is to assist initializing the key variables needed by the MVC
USTRUCT(BlueprintType)
struct FWidgetControllerParams
{
	GENERATED_BODY()

	FWidgetControllerParams() {}
	FWidgetControllerParams(APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
		: PlayerState(PS), AbilitySystemComponent(ASC), AttributeSet(AS) {}

	//Note - Uninitialized variables inside a struct generate warnings so setting them to nullptr to get around this
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<APlayerState> PlayerState = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAttributeSet> AttributeSet = nullptr;
};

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

public:
	UFUNCTION(BlueprintCallable)
	void SetWidgetControllerParams(const FWidgetControllerParams& WCParams);

	UFUNCTION(BlueprintCallable)
	virtual void BroadcastInitialValues();
	virtual void BindCallbacksToDependencies();

	UPROPERTY(BlueprintAssignable, Category = "GAS|Messages")
	FAbilityInfoSignature AbilityInfoDelegate;

	void BroadcastAbilityInfo();

	FOnReceiveInteractionSignature ReceiveInteractionDelegate;
	
protected:
	//Note - Currently project does NOT have a player controller. I baked in the controller elements into the player class. This may need to change as project progresses
	//TObjectPtr<APlayerController> PlayerController;
	UPROPERTY(BlueprintReadOnly, Category="WidgetController")
	TObjectPtr<APlayerState> PlayerState;
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UAttributeSet> AttributeSet;

	//Mayhem specific copies of the above types
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<AMayhemPlayerState> MayhemPlayerState;
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UMayhemAbilitySystemComponent> MayhemAbilitySystemComponent;
	UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
	TObjectPtr<UMayhemAttributeSet> MayhemAttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Widget Data")
	TObjectPtr<UAbilityInfo> AbilityInfo;

	AMayhemPlayerState* GetMayhemPS();
	UMayhemAbilitySystemComponent* GetMayhemASC();
	UMayhemAttributeSet* GetMayhemAS();

};
