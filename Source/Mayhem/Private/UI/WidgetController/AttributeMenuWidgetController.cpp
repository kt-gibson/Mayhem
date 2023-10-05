// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "AbilitySystem/Data/AttributeInfo.h"
//#include "MayhemGameplayTags.h"

void UAttributeMenuWidgetController::BindCallbacksToDependencies()
{
	UMayhemAttributeSet* AS = CastChecked<UMayhemAttributeSet>(AttributeSet);
	check(AttributeInfo);
	for (auto& Pair : AS->TagsToAttributes)
	{
		//Bind a delegate to each attribute value change delegate. This means we have a delegate from GAS triggering a delegate in the controller to broadcast the change to UI
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Value()).AddLambda(
			[this, Pair](const FOnAttributeChangeData& Data) {/*Need this for the lamba, and a copy of Pair so that we have it if the loop goes out of scope*/
				BroadcastAttributeInfo(Pair.Key, Pair.Value());
				//FMayhemAttributeInfo Info = AttributeInfo->FindAttributeInfoForTag(Pair.Key); //Capturing Pair in the functor
				//Info.AttributeValue = Pair.Value().GetNumericValue(AS); //Capturing AS in the functor (removed after refactor, keeping this for notes)
				//AttributeInfoDelegate.Broadcast(Info);
			}
		);
	}
}

//This function will retrieve the attribute set, iterate through it, and broadcast each attribute to any listeners
void UAttributeMenuWidgetController::BroadcastInitialValues()
{
	UMayhemAttributeSet* AS = CastChecked<UMayhemAttributeSet>(AttributeSet);
	check(AttributeInfo);
	for (auto& Pair : AS->TagsToAttributes)
	{
		BroadcastAttributeInfo(Pair.Key, Pair.Value());
		//FMayhemAttributeInfo Info = AttributeInfo->FindAttributeInfoForTag(Pair.Key);
		//Info.AttributeValue = Pair.Value().GetNumericValue(AS);
		//AttributeInfoDelegate.Broadcast(Info);
	}
}

void UAttributeMenuWidgetController::BroadcastAttributeInfo(const FGameplayTag& AttributeTag, const FGameplayAttribute& Attribute) const
{
	FMayhemAttributeInfo Info = AttributeInfo->FindAttributeInfoForTag(AttributeTag);
	Info.AttributeValue = Attribute.GetNumericValue(AttributeSet);
	AttributeInfoDelegate.Broadcast(Info);
}
