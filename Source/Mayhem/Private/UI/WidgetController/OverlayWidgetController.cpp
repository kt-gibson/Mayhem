// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/OverlayWidgetController.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "Player/MayhemPlayerState.h"
#include "AbilitySystem/Data/LevelUpInfo.h"
#include "MayhemGameplayTags.h"

void UOverlayWidgetController::BroadcastInitialValues()
{
	OnHealthChanged.Broadcast(GetMayhemAS()->GetHealth());
	OnMaxHealthChanged.Broadcast(GetMayhemAS()->GetMaxHealth());
	OnChaosChanged.Broadcast(GetMayhemAS()->GetChaos());
	OnMaxChaosChanged.Broadcast(GetMayhemAS()->GetMaxChaos());

}

void UOverlayWidgetController::BindCallbacksToDependencies()
{
	//Bind player state callbacks
	GetMayhemPS()->OnXPChangedDelegate.AddUObject(this, &UOverlayWidgetController::OnXPChanged);
	
	GetMayhemPS()->OnLevelChangedDelegate.AddLambda(
		[this](int32 NewLevel, bool bLevelUp)
		{
			OnPlayerLevelChangedDelegate.Broadcast(NewLevel, bLevelUp);
		}
	);

	//Bind attribute set callbacks

	//Retrieve attribute delegates set up in the MayhemAttributeSet class and bind on change listeners here
	//Note - This delegate is NOT dynamic multicast so need to use AddUObject
	//Bind health changed attribute delegate
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetMayhemAS()->GetHealthAttribute()).AddLambda(
		[this](const FOnAttributeChangeData& Data)
		{
			OnHealthChanged.Broadcast(Data.NewValue);
		}
	); //Converting from AddUObject to AddLambda
	//Bind max health changed attribute delegate
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetMayhemAS()->GetMaxHealthAttribute()).AddLambda(
		[this](const FOnAttributeChangeData& Data)
		{
			OnMaxHealthChanged.Broadcast(Data.NewValue);
		}
	); //Converting from AddUObject to AddLambda
	//Bind chaos changed attribute delegate
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetMayhemAS()->GetChaosAttribute()).AddLambda(
		[this](const FOnAttributeChangeData& Data)
		{
			OnChaosChanged.Broadcast(Data.NewValue);
		}
	); //Converting from AddUObject to AddLambda
	//Bind max chaos changed attribute delegate
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetMayhemAS()->GetMaxChaosAttribute()).AddLambda(
		[this](const FOnAttributeChangeData& Data)
		{
			OnMaxChaosChanged.Broadcast(Data.NewValue);
		}
	); //Converting from AddUObject to AddLambda

	//MUST cast generic ASC to Mayhem ASC so that the delegate can be accessed
	if (GetMayhemASC())
	{
		GetMayhemASC()->AbilityEquippedDelegate.AddUObject(this, &UOverlayWidgetController::OnAbilityEquipped);

		//What this block is doing is handling is two scenarios
		//1. Startup abilities have been given and broadcasts delegate before MayhemASC is bound
		//2. Abilities haven't been given yet and delegate needs to be bound
		//Basically we're not sure what order of the above two will happen at runtime.
		if (GetMayhemASC()->bStartupAbilitiesGiven) //Abilities given first and it's too late to bind. Simply call the function directly
		{
			BroadcastAbilityInfo(); //This is a parent class function - MayhemWidgetController
		}
		else //Abilities have NOT been given yet - bind the delegate function so that when they are given the listener will already be set up
		{
			GetMayhemASC()->AbilitiesGivenDelegate.AddUObject(this, &UOverlayWidgetController::BroadcastAbilityInfo); //Bind local function to Mayhem ASC delegate (AddUObject used since this is just a multicast delegate
		}
	}
}

//This function uses nested delegates to broadcast the initial abilities and their info to any listening widgets
/*void UOverlayWidgetController::OnInitializeStartupAbilities(UMayhemAbilitySystemComponent* InMayhemAbilitySystemComponent)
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
	
	BroadcastDelegate.BindLambda([this](const FGameplayAbilitySpec& AbilitySpec)
		{
			FMayhemAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(MayhemAbilitySystemComponent->GetAbilityTagFromSpec(AbilitySpec));
			Info.InputTag = MayhemAbilitySystemComponent->GetInputTagFromSpec(AbilitySpec);
			AbilityInfoDelegate.Broadcast(Info);
		});
	GetMayhemASC()->ForEachAbility(BroadcastDelegate);
}*/

//This function listens for XP changes, calculates the percent the XP should be set to, and broadcasts that value.
void UOverlayWidgetController::OnXPChanged(int32 NewXP)
{
	const ULevelUpInfo* LevelUpInfo = GetMayhemPS()->LevelUpInfo;
	checkf(LevelUpInfo, TEXT("Unable to find LevelUpInfo. Please fill out MayhemPlayerState blueprint."));

	const int32 Level = LevelUpInfo->FindLevelForXP(NewXP);
	const int32 MaxLevel = LevelUpInfo->LevelUpInformation.Num();

	//Need to calculate what the percent bar should be relative to the player's current level, even after leveling up
	if (Level <= MaxLevel && Level > 0)
	{
		const int32 LevelUpRequirement = LevelUpInfo->LevelUpInformation[Level].LevelUpRequirement;
		const int32 PreviousLevelUpRequirement = LevelUpInfo->LevelUpInformation[Level - 1].LevelUpRequirement;

		const int32 DeltaLevelRequirement = LevelUpRequirement - PreviousLevelUpRequirement;
		const int32 XPForThisLevel = NewXP - PreviousLevelUpRequirement;

		const float XPBarPercent = static_cast<float>(XPForThisLevel) / static_cast<float>(DeltaLevelRequirement);

		OnXPPercentChangedDelegate.Broadcast(XPBarPercent);
	}
}

void UOverlayWidgetController::OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot) const
{
	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

	FMayhemAbilityInfo LastSlotInfo;
	LastSlotInfo.StatusTag = GameplayTags.Abilities_Status_Unlocked;
	LastSlotInfo.InputTag = PreviousSlot;
	LastSlotInfo.AbilityTag = GameplayTags.Abilities_None;

	//Broadcast empty info if PreviousSlot is a valid slot. Only if equipping an already equipped spell
	AbilityInfoDelegate.Broadcast(LastSlotInfo);

	FMayhemAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
	Info.StatusTag = Status;
	Info.InputTag = Slot;
	//Broadcast info for the new slot
	AbilityInfoDelegate.Broadcast(Info);
}

/*void UOverlayWidgetController::HealthChanged(const FOnAttributeChangeData& Data) const
{
	OnHealthChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::MaxHealthChanged(const FOnAttributeChangeData& Data) const
{
	OnMaxHealthChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::ChaosChanged(const FOnAttributeChangeData& Data) const
{
	OnChaosChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::MaxChaosChanged(const FOnAttributeChangeData& Data) const
{
	OnMaxChaosChanged.Broadcast(Data.NewValue);
}*/
