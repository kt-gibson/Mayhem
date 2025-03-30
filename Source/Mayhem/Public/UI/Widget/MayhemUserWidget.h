// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "MayhemUserWidget.generated.h"

class UWidgetAnimation;

//This ENUM is used specifically for returning AI actions in the level select flow.
//Could make this a subclassed set of items but it's only used in one area and subclassing is likely going to be a pain.
UENUM(BlueprintType)
enum class EAIActionDecision : uint8
{
	Play_Card,
	Attack,
	Realm_Discard,
	End_Turn
};

USTRUCT(BlueprintType)
struct FAIDecision
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	EAIActionDecision AIDecision = EAIActionDecision::End_Turn;

	UPROPERTY(BlueprintReadOnly)
	int32 AIChosenAttackCardIdx = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 AIChosenTargetCardIdx = 0;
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

// This struct contains all the necessary data for altering card assets dynamically
USTRUCT(BlueprintType)
struct FCardDisplayData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FString CardTitle;

	UPROPERTY(BlueprintReadWrite)
	FString CardDescription;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<const UTexture2D> CardImage;

	UPROPERTY(BlueprintReadWrite)
	FLinearColor CardBackgroundColor;

	UPROPERTY(BlueprintReadWrite)
	FGameplayTag CardOwnerTag;

	UPROPERTY(BlueprintReadWrite)
	FGameplayTag CardGameplayEffectTag;

	UPROPERTY(BlueprintReadWrite)
	FGameplayTag CardAttributeTag;

	UPROPERTY(BlueprintReadWrite)
	int32 CardHealth;

	UPROPERTY(BlueprintReadWrite)
	int32 CardDamage;

	UPROPERTY(BlueprintReadWrite)
	bool isPlayer;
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

	UFUNCTION(BlueprintCallable)
	void SetAnimationTranslation(const FVector2D& NewPosition);

	UFUNCTION(BlueprintCallable, Category = "Animation")
	void CreateMoveAnimation(FVector2D TargetPosition);

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UObject> WidgetController; //Note - This is meant to be very generic. Adds versatility

	UPROPERTY(Transient)
	TObjectPtr<UWidgetAnimation> WidgetAnimation;  // Store the animation

protected:
	UFUNCTION(BlueprintImplementableEvent)
	void WidgetControllerSet(); //Whenever widget controller is set we'll call this to act as a 'begin play' of sorts

	UPROPERTY(BlueprintReadWrite, Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> NewAnimation;

private:
	void ModifyAnimationTrack(UWidgetAnimation* Animation, const FVector2D& NewPosition);

};
