// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/SpellMenuWidgetController.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "Player/MayhemPlayerState.h"

void USpellMenuWidgetController::BroadcastInitialValues()
{
	BroadcastAbilityInfo();
	SpellPointsChanged.Broadcast(GetMayhemPS()->GetSpellPoints());
}

void USpellMenuWidgetController::BindCallbacksToDependencies()
{
	//Bind to ASC AbilityStatusChangedDelegate and broadcast any ability changes to the spell menu UI
	//REFACTOR: Most of this can likely go. Just need to either have a tag as available or none. New concept is you either have an ability or you don't
	GetMayhemASC()->AbilityStatusChangedDelegate.AddLambda([this](const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 NewLevel)
		{
			//If the ability in question is currently selected get the button bool logic and broadcast to BP
			/*if (SelectedAbility.Ability.MatchesTagExact(AbilityTag))
			{
				SelectedAbility.Status = StatusTag;

				bool bEnableSpendPoints = false;
				bool bEnableEquip = false;
				const FGameplayAbilitySpec* AbilitySpec = GetMayhemASC()->GetSpecFromAbilityTag(SelectedAbility.Ability);
				bool bIsPassive = AbilitySpec == nullptr ? false : GetMayhemASC()->IsPassiveAbility(*AbilitySpec);
				//ShouldEnableButtons(StatusTag, CurrentSpellPoints, bEnableSpendPoints, bEnableEquip, bIsPassive);
				FString Description;
				FString NextLevelDescription;
				GetMayhemASC()->GetDescriptionsByAbilityTag(AbilityTag, Description, NextLevelDescription);
				SpellGlobeSelectedDelegate.Broadcast(bEnableSpendPoints, bEnableEquip, Description, NextLevelDescription);
			}*/

			if (AbilityInfo)
			{
				FMayhemAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
				Info.StatusTag = StatusTag;
				AbilityInfoDelegate.Broadcast(Info);
			}
		}
	);

	GetMayhemASC()->AbilityEquippedDelegate.AddUObject(this, &USpellMenuWidgetController::OnAbilityEquipped);

	GetMayhemPS()->OnSpellPointsChangedDelegate.AddLambda([this](int32 SpellPoints)
		{
			SpellPointsChanged.Broadcast(SpellPoints);
			CurrentSpellPoints = SpellPoints;

			//If spell points changed, rebroadcast button logic to BP
			//REFACTOR: Everything below can likely go
			//bool bEnableSpendPoints = false;
			//bool bEnableEquip = false;
			//const FGameplayAbilitySpec* AbilitySpec = GetMayhemASC()->GetSpecFromAbilityTag(SelectedAbility.Ability);
			//bool bIsPassive = AbilitySpec == nullptr ? false : GetMayhemASC()->IsPassiveAbility(*AbilitySpec);
			//ShouldEnableButtons(SelectedAbility.Status, CurrentSpellPoints, bEnableSpendPoints, bEnableEquip, bIsPassive);
			//FString Description;
			//FString NextLevelDescription;
			//GetMayhemASC()->GetDescriptionsByAbilityTag(SelectedAbility.Ability, Description, NextLevelDescription);
			//SpellGlobeSelectedDelegate.Broadcast(bEnableSpendPoints, bEnableEquip, Description, NextLevelDescription);
		}
	);
}

//REFACTOR: Likely no longer need this function as selecting spells is now gone
/*void USpellMenuWidgetController::SpellGlobeSelected(const FGameplayTag& AbilityTag)
{
	//If another globe is selected broadcast the delegate to stop
	if (bWaitingForEquipSelection)
	{
		//Kept this as SelectedAbility.Ability because the input AbilityTag is for the one being selected. This should be referencing what's CURRENTLY selected so the delegate
		//listener correctly plays the unselect animation
		const FGameplayTag SelectedAbilityType = AbilityInfo->FindAbilityInfoForTag(SelectedAbility.Ability).AbilityType;
		StopWaitingForEquipDelegate.Broadcast(SelectedAbilityType);
		bWaitingForEquipSelection = false;
	}

	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();
	const int32 SpellPoints = GetMayhemPS()->GetSpellPoints();
	FGameplayTag AbilityStatus;

	const bool bTagValid = AbilityTag.IsValid();
	const bool bTagNone = AbilityTag.MatchesTag(GameplayTags.Abilities_None);
	const FGameplayAbilitySpec* AbilitySpec = GetMayhemASC()->GetSpecFromAbilityTag(AbilityTag);
	const bool bSpecValid = AbilitySpec != nullptr;

	if (!bTagValid || bTagNone || !bSpecValid)
	{
		AbilityStatus = GameplayTags.Abilities_Status_Locked;
	}
	else
	{
		AbilityStatus = GetMayhemASC()->GetStatusFromSpec(*AbilitySpec);
	}

	//Know status of ability. Set the selected ability status
	SelectedAbility.Ability = AbilityTag;
	SelectedAbility.Status = AbilityStatus;

	//Check what combination of button options should be set and broadcast to BP.
	bool bEnableSpendPoints = false;
	bool bEnableEquip = false;
	bool bIsPassive = AbilitySpec == nullptr ? false : GetMayhemASC()->IsPassiveAbility(*AbilitySpec);
	ShouldEnableButtons(AbilityStatus, SpellPoints, bEnableSpendPoints, bEnableEquip, bIsPassive);
	FString Description;
	FString NextLevelDescription;
	GetMayhemASC()->GetDescriptionsByAbilityTag(AbilityTag, Description, NextLevelDescription);
	SpellGlobeSelectedDelegate.Broadcast(bEnableSpendPoints, bEnableEquip, Description, NextLevelDescription);
}

//REFACTOR: Can likely go as spells now level up on their own
void USpellMenuWidgetController::SpendPointButtonPressed()
{
	if (GetMayhemASC())
	{
		GetMayhemASC()->ServerSpendSpellPoint(SelectedAbility.Ability);
	}
}

//This function will tell the widget to remove the select animation
//REFACTOR: Everything below can likely go
void USpellMenuWidgetController::GlobeDeselect()
{
	if (bWaitingForEquipSelection)
	{
		const FGameplayTag SelectedAbilityType = AbilityInfo->FindAbilityInfoForTag(SelectedAbility.Ability).AbilityType;
		StopWaitingForEquipDelegate.Broadcast(SelectedAbilityType);
		bWaitingForEquipSelection = false;
	}

	SelectedAbility.Ability = FMayhemGameplayTags::Get().Abilities_None;
	SelectedAbility.Status = FMayhemGameplayTags::Get().Abilities_Status_Locked;

	SpellGlobeSelectedDelegate.Broadcast(false, false, FString(), FString());
}

//This function will tell the widget to display the relevant equip animation
//REFACTOR: Everything below can likely go because equip is now click and drag
void USpellMenuWidgetController::EquipButtonPressed()
{
	const FGameplayTag AbilityType = AbilityInfo->FindAbilityInfoForTag(SelectedAbility.Ability).AbilityType;
	WaitForEquipDelegate.Broadcast(AbilityType);
	bWaitingForEquipSelection = true;

	const FGameplayTag SelectedStatus = GetMayhemASC()->GetStatusFromAbilityTag(SelectedAbility.Ability);
	if (SelectedStatus.MatchesTagExact(FMayhemGameplayTags::Get().Abilities_Status_Equipped))
	{
		SelectedSlot = GetMayhemASC()->GetInputTagFromAbilityTag(SelectedAbility.Ability);
	}
}

//REFACTOR: Everything below can likely go
void USpellMenuWidgetController::SpellRowGlobePressed(const FGameplayTag& SlotTag, const FGameplayTag& AbilityType)
{
	if (!bWaitingForEquipSelection) return;
	//Note: Passives are always given - so ignoring lecture 299 where checking for offensive skill in passive slot
	const FGameplayTag& SelectedAbilityType = AbilityInfo->FindAbilityInfoForTag(SelectedAbility.Ability).AbilityType;

	GetMayhemASC()->ServerEquipAbility(SelectedAbility.Ability, SlotTag); //Call the equip ability function to handle clearing current slot info and applying new ones for incoming slot choice.
}*/

void USpellMenuWidgetController::SpellDragDropEquip(const FGameplayTag& SlotTag, const FGameplayTag& AbilityTag)
{
	GetMayhemASC()->ServerEquipAbility(AbilityTag, SlotTag);
}

void USpellMenuWidgetController::GetAbilityDescription(const FGameplayTag& AbilityTag, FString& OutTitle, FString& OutDescription/*, FString& OutNextLevelDescription*/)
{
	GetMayhemASC()->GetDescriptionByAbilityTag(AbilityTag, OutTitle, OutDescription);
}

//This function listens for a delegate broadcast from MayhemASC and will broadcast to widgets
//REFACTOR: Review how tags are removed and assigned. Only need Unlocked / available and None. Eligible status is now irrelevant
void USpellMenuWidgetController::OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot)
{
	//bWaitingForEquipSelection = false; //remove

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
	 
	StopWaitingForEquipDelegate.Broadcast(AbilityInfo->FindAbilityInfoForTag(AbilityTag).AbilityType); //Stop playing animations if they're playing //remove
	SpellGlobeReassignedDelegate.Broadcast(AbilityTag); //remove - don't think is actually assigned a listener? Test this one out
	//GlobeDeselect(); //Clear descriptions and disable buttons //remove
}

//Currently hacked in bIsPassive to check. This requires callers to get the Spec and use IsPassiveAbility on the ASC to provide this variable. Consider refactoring to have only one call for Spec done inside this function
//REFACTOR: Everything below can likely go
/*void USpellMenuWidgetController::ShouldEnableButtons(const FGameplayTag& AbilityStatus, int32 SpellPoints, bool& bShouldEnableSpellPointsButton, bool& bShouldEnableEquipButton, bool bIsPassive)
{
	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

	bShouldEnableSpellPointsButton = false;
	bShouldEnableEquipButton = false;
	if (AbilityStatus.MatchesTagExact(GameplayTags.Abilities_Status_Equipped))
	{
		if (!bIsPassive)
			bShouldEnableEquipButton = true;
		if (SpellPoints > 0)
		{
			bShouldEnableSpellPointsButton = true;
		}
	}
	else if (AbilityStatus.MatchesTagExact(GameplayTags.Abilities_Status_Eligible))
	{
		if (SpellPoints > 0)
		{
			bShouldEnableSpellPointsButton = true;
		}
	}
	else if (AbilityStatus.MatchesTagExact(GameplayTags.Abilities_Status_Unlocked))
	{
		if (!bIsPassive)
			bShouldEnableEquipButton = true;
		if (SpellPoints > 0)
		{
			bShouldEnableSpellPointsButton = true;
		}
	}
}*/
