// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/MayhemWidgetController.h"
#include "Player/MayhemPlayerState.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"

void UMayhemWidgetController::SetWidgetControllerParams(const FWidgetControllerParams& WCParams)
{
	PlayerState = WCParams.PlayerState;
	AbilitySystemComponent = WCParams.AbilitySystemComponent;
	AttributeSet = WCParams.AttributeSet;
}

//Note - left empty as child classes will override
void UMayhemWidgetController::BroadcastInitialValues()
{

}

//Note - left empty as child classes will override
void UMayhemWidgetController::BindCallbacksToDependencies()
{

}

void UMayhemWidgetController::BroadcastAbilityInfo()
{
	if (!GetMayhemASC()->bStartupAbilitiesGiven) return;

	FForEachAbility BroadcastDelegate; //Delegate that will be invoked when ForEachAbility function is called
	//This anonymous function takes the Ability Spec as a param and builds the Ability Info for each ability
	/*Order of execution is as follows(this is a bit abstract)
	* 1. Broadcast Delegate of delegate type FForEachAbility is declared (definition in MayhemAbilitySystemComponent
	* 2. Bind a lambda function to BroadcastDelegate that gets the AbilityInfo using the parent function MayhemASC and an AbilitySpec provided by receiver of this delegate (MayhemAbilitySystemComponent in this example)
	* 3. lambda function will then broadcast the ability info delegate to any listeners using the Info param built
	*
	* OnInitializeStartupAbilities -> Build lamda with a delegate nested inside. Bind lambda to another delegate FForEachAbility
	* MayhemAbilitySystemComponent->ForEachAbility(BroadcastDelegate) -> This calls ForEachAbility function with prebuilt lambda that will loop through each ability and invoke the lambda (and its delegate)
	* MayhemAbilitySystemComponent then invokes FAbilityInfoSignature (AbilityInfoDelegate), which broadcasts Input tags for a given ability to any listeners
	*
	* Essentially we take a delegate, bind a lambda to it that contains another delegate, and daisy chain the logic so that the final delegate call will broadcast to any listening widgets
	*/
	BroadcastDelegate.BindLambda([this](const FGameplayAbilitySpec& AbilitySpec)
		{
			FMayhemAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(MayhemAbilitySystemComponent->GetAbilityTagFromSpec(AbilitySpec));
			Info.InputTag = MayhemAbilitySystemComponent->GetInputTagFromSpec(AbilitySpec);
			Info.StatusTag = MayhemAbilitySystemComponent->GetStatusFromSpec(AbilitySpec);
			AbilityInfoDelegate.Broadcast(Info);
		});
	GetMayhemASC()->ForEachAbility(BroadcastDelegate);
}

AMayhemPlayerState* UMayhemWidgetController::GetMayhemPS()
{
	if (MayhemPlayerState == nullptr)
	{
		MayhemPlayerState = Cast<AMayhemPlayerState>(PlayerState);
	}

	return MayhemPlayerState;
}

UMayhemAbilitySystemComponent* UMayhemWidgetController::GetMayhemASC()
{
	if (MayhemAbilitySystemComponent == nullptr)
	{
		MayhemAbilitySystemComponent = Cast<UMayhemAbilitySystemComponent>(AbilitySystemComponent);
	}

	return MayhemAbilitySystemComponent;
}

UMayhemAttributeSet* UMayhemWidgetController::GetMayhemAS()
{
	if (MayhemAttributeSet == nullptr)
	{
		MayhemAttributeSet = Cast<UMayhemAttributeSet>(AttributeSet);
	}

	return MayhemAttributeSet;
}
