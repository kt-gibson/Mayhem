// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/MayhemGameplayAbilityBase.h"
#include "AbilitySystem/Abilities/MayhemDamageGameplayAbility.h"
#include "Mayhem/MayhemLogChannels.h"
#include "MayhemGameplayTags.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Interaction/PlayerInterface.h"
#include "Game/LoadScreenSaveGame.h"
#include "AbilitySystem/Data/SpellLevelUpInfo.h"
#include "AbilitySystem/Abilities/MayhemPassiveAbility.h"
#include "AbilitySystem/Abilities/MayhemPassiveAbilityCard.h"

//This function will register the ability system to the deledate found in ASC. It is call by AFireMage::InitAbilityActorInfo()
void UMayhemAbilitySystemComponent::AbilityActorInfoSet()
{
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UMayhemAbilitySystemComponent::EffectApplied); // Bind this function to the delegate in ability system component
}

void UMayhemAbilitySystemComponent::AddCharacterAbilitiesFromSaveData(ULoadScreenSaveGame* SaveData)
{
	for (const FSavedAbility& Data : SaveData->SavedAbilities)
	{
		const TSubclassOf<UGameplayAbility> LoadedAbilityClass = Data.GameplayAbility;
		
		FGameplayAbilitySpec LoadedAbilitySpec = FGameplayAbilitySpec(LoadedAbilityClass, Data.AbilityLevel);

		LoadedAbilitySpec.DynamicAbilityTags.AddTag(Data.AbilitySlot);
		LoadedAbilitySpec.DynamicAbilityTags.AddTag(Data.AbilityStatus);

		if (Data.AbilityType == FMayhemGameplayTags::Get().Abilities_Type_Offensive ||
			Data.AbilityType == FMayhemGameplayTags::Get().Abilities_Type_Hand_Left ||
			Data.AbilityType == FMayhemGameplayTags::Get().Abilities_Type_Hand_Right)
		{
			GiveAbility(LoadedAbilitySpec);
		}
		else if (Data.AbilityType == FMayhemGameplayTags::Get().Abilities_Type_Passive)
		{
			if (Data.AbilityStatus.MatchesTagExact(FMayhemGameplayTags::Get().Abilities_Status_Equipped))
			{
				GiveAbilityAndActivateOnce(LoadedAbilitySpec);
			}
			else
			{
				GiveAbility(LoadedAbilitySpec);
			}
		}
	}

	bStartupAbilitiesGiven = true;
	AbilitiesGivenDelegate.Broadcast();
}

//This function will iterate through all startup abilities defined in blueprint and give that ability to the owning actor. Called by AFireMage::InitAbilityActorInfo()
void UMayhemAbilitySystemComponent::AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbilities)
{
	for (const TSubclassOf<UGameplayAbility> AbilityClass : StartupAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1); //Need to create an ability spec to pass into GAS to grant ability
		if (const UMayhemGameplayAbilityBase* MayhemAbility = Cast<UMayhemGameplayAbilityBase>(AbilitySpec.Ability))
		{
			AbilitySpec.DynamicAbilityTags.AddTag(MayhemAbility->StartupInputTag);
			AbilitySpec.DynamicAbilityTags.AddTag(FMayhemGameplayTags::Get().Abilities_Status_Equipped);
			GiveAbility(AbilitySpec);
		}
		//GiveAbilityAndActivateOnce(AbilitySpec);
	}
	bStartupAbilitiesGiven = true;
	AbilitiesGivenDelegate.Broadcast(); //Once abilities are given broadcast them so overlay widget controller can access and push to UI
}

void UMayhemAbilitySystemComponent::AddCharacterPassiveAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupPassiveAbilities)
{
	for (const TSubclassOf<UGameplayAbility> AbilityClass : StartupPassiveAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1); //Need to create an ability spec to pass into GAS to grant ability
		AbilitySpec.DynamicAbilityTags.AddTag(FMayhemGameplayTags::Get().Abilities_Status_Equipped);
		GiveAbilityAndActivateOnce(AbilitySpec);
	}
}

void UMayhemAbilitySystemComponent::AbilityInputTagPressed(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

	const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities()) //Get all abilities that can be activated
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputPressed(AbilitySpec); //This sets a bool on the spec that the input is being pressed
			if (AbilitySpec.IsActive())
			{
				/*
					Perform a check here to see if the ability is desynced and stuck as active.This is a bug that happens when
					two abilities have a small 0.1s fraction of overlap where one is ending and the other is beginning.
					This results in the first ability not ending properly and thus getting stuck.

					If the ability is NOT on cooldown and does NOT have a channeling tag applied on activation then it is 'stuck' and needs to be ended

					Things to check:

					1. Does the actor possess the cooldown tag for the ability whose activation input was pressed?
					2. Does the actor posses the Abilities.Channeling tag that will be granted by channeling abilities?

					If both resolve to FALSE then this likely means the ability got stuck in the active state and needs to be reset.
				*/

				UGameplayAbility* AbilityInstance = AbilitySpec.Ability.Get();
				const FGameplayTagContainer* CooldownTags = AbilityInstance->GetCooldownTags();
				const FGameplayTagContainer ChannelingTag = FGameplayTagContainer(GameplayTags.Abilities_Channeling);
				const bool bHasChannelingTag = HasAnyMatchingGameplayTags(ChannelingTag);
				const bool bHasActiveCooldown = HasAnyMatchingGameplayTags(*CooldownTags);

				//If the ability is not on cooldown and is not actively channeling an animation in the animation blueprint then it is
				//likely stuck and needs to be manually cancelled and re-activated
				if (!bHasActiveCooldown && !bHasChannelingTag)
				{
					UE_LOG(LogTemp, Warning, TEXT("Stuck ability detected: %s. Cancelling..."), *AbilityInstance->GetName());
					CancelAbility(AbilityInstance);
					TryActivateAbility(AbilitySpec.Handle);
				}

				InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, AbilitySpec.Handle, AbilitySpec.ActivationInfo.GetActivationPredictionKey());
			}
		}
	}
}

//This function tries to activate an ability if the associated input is held. It serves as an input component handler
void UMayhemAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities()) //Get all abilities that can be activated
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputPressed(AbilitySpec); //This sets a bool on the spec that the input is being pressed
			if (!AbilitySpec.IsActive())
			{
				TryActivateAbility(AbilitySpec.Handle); //Try to activate the ability
			}
		}
	}
}

//This function tries to activate an ability if the associated input is released. It serves as an input component handler
void UMayhemAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities()) //Get all abilities that can be activated
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag) && AbilitySpec.IsActive())
		{
			AbilitySpecInputReleased(AbilitySpec); //This sets a bool on the spec that the input is being released
			//This line allows for wait input released to be used in BP - same is needed for input tag held
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, AbilitySpec.Handle, AbilitySpec.ActivationInfo.GetActivationPredictionKey());
		}
	}
}

//This function takes a delegate and loops through each ability available to an actor. On each iteration it broadcasts the delegate, which in this instance contains
//a lambda function with another delegate inside (called by overlay widget controller). The end result is that ability info is broadcast to widgets.
//This function saves the amount of iterating and broadcasting needed to accomplish this result
void UMayhemAbilitySystemComponent::ForEachAbility(const FForEachAbility& Delegate)
{
	FScopedAbilityListLock ActiveScopeLock(*this); //This statement locks the ASC in case changes are pending so that the loop can do its thing without changes being applied
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!Delegate.ExecuteIfBound(AbilitySpec))
		{
			UE_LOG(LogMayhem, Error, TEXT("Failed to execute delegate in %hs"), __FUNCTION__);//%hs and __FUNCTION__ tells system to log function name we're currently in
		}
	}
}

void UMayhemAbilitySystemComponent::AddToSpellXP(int32 InSpellXP, const USpellLevelUpInfo* SpellLevelUpInfo)
{
	const TArray<FGameplayAbilitySpec> Abilities = GetActivatableAbilities();
	const int32 PartitionedXP = InSpellXP / Abilities.Num(); //Be wary of zero division FYI

	for (const FGameplayAbilitySpec& AbilitySpec : Abilities)
	{
		if (UMayhemGameplayAbilityBase* GABase = Cast<UMayhemGameplayAbilityBase>(AbilitySpec.Ability.Get()))
		{
			const float CurrentAbilityXP = GABase->GetCurrentXP();
			const float CurrentAbilityLevel = GABase->GetCurrentLevel();
			const float MaxAbilityLevel = GABase->GetMaxLevel();

			//If ability is already at max level do nothing - possible future iteration could have it grant its xp amongst remaining abilities
			if (CurrentAbilityLevel >= MaxAbilityLevel) continue;

			//Using the level up info, calculate how many levels (if any) were gained and set the XP and Level on the ability itself
			TArray<FGameplayTag> Keys;
			SpellLevelUpInfo->SpellLevelUpInfoMap.GetKeys(Keys);

			for (const FGameplayTag& AbilityTag : Keys)
			{
				if (GABase->AbilityTags.HasTag(AbilityTag))
				{
					// Matched the ability to the Spell XP struct entry. Now calculate XP and level ups
					int32 NumLevelUps = 0;
					int32 LevelOffset = 1;
					int32 NextLevelXP = SpellLevelUpInfo->FindXPForLevel(AbilityTag, CurrentAbilityLevel + LevelOffset);
					const int32 NewAbilityXP = CurrentAbilityXP + (InSpellXP * GABase->GetXPModifer()); //Scale XP given based on XP modifier

					//If they didn't gain a level then this will just exit
					//Keep checking for level ups until the ability XP no longer exceed the NextLevelXP
					//NOTE: Need to also check if ability is actually unlocked before giving it XP!
					while (NewAbilityXP >= NextLevelXP)
					{
						if (!SpellLevelUpInfo->IsValidLevel(AbilityTag, CurrentAbilityLevel + LevelOffset))
							break;
						NumLevelUps++;
						LevelOffset++;
						NextLevelXP = SpellLevelUpInfo->FindXPForLevel(AbilityTag, CurrentAbilityLevel + LevelOffset);
					}

					GABase->AddToCurrentXP(NewAbilityXP);

					//Actually level up ability and assign level to GABase
					if (NumLevelUps > 0)
					{
						//Calling MarkAbilitySpecDirty using the AbilitySpecs doesn't work for some reason (might be because I have it as a ref)
						FGameplayAbilitySpec* SpecToMod = GetSpecFromAbilityTag(AbilityTag);
						SpecToMod->Level += NumLevelUps;
						MarkAbilitySpecDirty(*SpecToMod);
						GABase->AddToCurrentLevel(NumLevelUps);
					}
				}
			}
		}
	}
}

//This function will take an ability spec and attempt to retrieve the ability tag from the tag hierarchy
FGameplayTag UMayhemAbilitySystemComponent::GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	if (AbilitySpec.Ability)
	{
		for (FGameplayTag Tag : AbilitySpec.Ability.Get()->AbilityTags)
		{
			if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Abilities"))))
			{
				return Tag;
			}
		}
	}
	return FGameplayTag();
}

FGameplayTag UMayhemAbilitySystemComponent::GetInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	for (FGameplayTag Tag : AbilitySpec.DynamicAbilityTags)
	{
		if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("InputTag"))))
		{
			return Tag;
		}
	}

	return FGameplayTag();
}

FGameplayTag UMayhemAbilitySystemComponent::GetStatusFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	for (FGameplayTag StatusTag : AbilitySpec.DynamicAbilityTags)
	{
		if (StatusTag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Abilities.Status"))))
		{
			return StatusTag;
		}
	}

	return FGameplayTag();
}

FGameplayTag UMayhemAbilitySystemComponent::GetStatusFromAbilityTag(const FGameplayTag& AbilityTag)
{
	if (const FGameplayAbilitySpec* Spec = GetSpecFromAbilityTag(AbilityTag))
	{
		return GetStatusFromSpec(*Spec);
	}
	return FGameplayTag();
}

FGameplayTag UMayhemAbilitySystemComponent::GetInputTagFromAbilityTag(const FGameplayTag& AbilityTag)
{
	if (const FGameplayAbilitySpec* Spec = GetSpecFromAbilityTag(AbilityTag))
	{
		return GetInputTagFromSpec(*Spec);
	}
	return FGameplayTag();
}

//Using the Ability Spec and Ability Info items, determine if the ability in question is a passive.
//Note: Current project design will have passives active on purchase with no need to equip.
bool UMayhemAbilitySystemComponent::IsPassiveAbility(const FGameplayAbilitySpec& Spec) const
{
	const UAbilityInfo* AbilityInfo = UMayhemAbilitySystemBPLibrary::GetAbilityInfo(GetAvatarActor());
	const FGameplayTag AbilityTag = GetAbilityTagFromSpec(Spec);
	const FMayhemAbilityInfo& Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
	const FGameplayTag AbilityType = Info.AbilityType;
	return AbilityType.MatchesTagExact(FMayhemGameplayTags::Get().Abilities_Type_Passive);
}

//This function gets an ability spec as a pointer so the caller can do a nullptr check
FGameplayAbilitySpec* UMayhemAbilitySystemComponent::GetSpecFromAbilityTag(const FGameplayTag& AbilityTag)
{
	//Lock the ability list to handle scenario where abilities might be added/removed
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		for (FGameplayTag Tag : AbilitySpec.Ability.Get()->AbilityTags)
		{
			if (Tag.MatchesTag(AbilityTag))
			{
				return &AbilitySpec; //Return the ability spec ptr if found
			}
		}
	}

	return nullptr;
}

//This function will iterate through the ability info data asset and check for any new eligible abilities based on level requirement
void UMayhemAbilitySystemComponent::UpdateAbilityStatuses(int32 Level)
{
	UAbilityInfo* AbilityInfo = UMayhemAbilitySystemBPLibrary::GetAbilityInfo(GetAvatarActor());
	for (const FMayhemAbilityInfo& Info : AbilityInfo->AbilityInformation)
	{
		if (!Info.AbilityTag.IsValid()) continue;
		if (Level < Info.LevelRequirement) continue; //Don't bother with further checks if player's level is ineligible to access ability
		//If this returns nullptr then we know this ability is NOT part of activatable abilities
		if (GetSpecFromAbilityTag(Info.AbilityTag) == nullptr)
		{
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Info.Ability, 1); //TODO: Change this to param when loading from disk is implemented
			AbilitySpec.DynamicAbilityTags.AddTag(FMayhemGameplayTags::Get().Abilities_Status_Eligible); //Give the new ability an eligible status so player can purchase it (even though it's given, they can't use it)
			GiveAbility(AbilitySpec);
			MarkAbilitySpecDirty(AbilitySpec); //IMPORTANT: This FORCES replication of the ability spec
			ClientUpdateAbilityStatus(Info.AbilityTag, FMayhemGameplayTags::Get().Abilities_Status_Eligible, 1); //2024-09-10 - This likely needs refactoring after stripping down spell widget controller
		}
	}
}

void UMayhemAbilitySystemComponent::ServerSpendSpellPoint_Implementation(const FGameplayTag& AbilityTag)
{
	if (FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag))
	{
		//Spend the spell point
		if (GetAvatarActor()->Implements<UPlayerInterface>())
		{
			IPlayerInterface::Execute_AddToSpellPoints(GetAvatarActor(), -1);
		}

		const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();
		FGameplayTag Status = GetStatusFromSpec(*AbilitySpec);
		//If we're spending on a point on an eligible tag then it must become unlocked
		if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Eligible))
		{
			//Abilities should only ever have ONE status tag. Remove the old one and add the new one
			AbilitySpec->DynamicAbilityTags.RemoveTag(GameplayTags.Abilities_Status_Eligible);
			AbilitySpec->DynamicAbilityTags.AddTag(GameplayTags.Abilities_Status_Unlocked);
			Status = GameplayTags.Abilities_Status_Unlocked;

			//If this is a passive ability, activate it. Current design has passives ALWAYS active.
			if (IsPassiveAbility(*AbilitySpec))
			{
				if (!(*AbilitySpec).IsActive())
				{
					TryActivateAbility((*AbilitySpec).Handle); //Try to activate the ability
					//Set the passive ability status to equipped
					AbilitySpec->DynamicAbilityTags.RemoveTag(GetStatusFromSpec(*AbilitySpec));
					AbilitySpec->DynamicAbilityTags.AddTag(GameplayTags.Abilities_Status_Equipped);
				}
			}
		}
		//Ability is unlocked / equipped meaning we have it. Player wants to upgrade it
		else if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Equipped) || Status.MatchesTagExact(GameplayTags.Abilities_Status_Unlocked))
		{
			//No status changed needed. Must update it's ability level instead.
			AbilitySpec->Level += 1; //This increases the level without ending the current ability instance
		}
		ClientUpdateAbilityStatus(AbilityTag, Status, AbilitySpec->Level); //Broadcast ability change //2024-09-10 - This likely needs refactoring after stripping down spell widget controller
		MarkAbilitySpecDirty(*AbilitySpec); //Force replication
	}
}

//Note - 345 enhances this. Review if needed
void UMayhemAbilitySystemComponent::ServerEquipAbility_Implementation(const FGameplayTag& AbilityTag, const FGameplayTag& Slot)
{
	if (FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag))
	{
		//First passive implementation attempt - Return early if this is a passive ability as current design has passives always active.
		//if (IsPassiveAbility(*AbilitySpec))
		//	return;

		const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get();
		const FGameplayTag& PrevSlot = GetInputTagFromSpec(*AbilitySpec);
		const FGameplayTag& Status = GetStatusFromSpec(*AbilitySpec);

		const bool bStatusValid = Status == GameplayTags.Abilities_Status_Equipped || Status == GameplayTags.Abilities_Status_Unlocked;
		if (bStatusValid)
		{
			//Remove this InputTag (slot) from any ability that has it.
			ClearAbilitiesOfSlot(Slot);
			//Clear this ability's slot, just in case it's a different slot
			ClearSlot(AbilitySpec);
			//Now, assign this ability to this slot
			AbilitySpec->DynamicAbilityTags.AddTag(Slot);
			if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Unlocked))
			{
				AbilitySpec->DynamicAbilityTags.RemoveTag(GameplayTags.Abilities_Status_Unlocked); // Refactor later - Change this to GerStatusFromSpec call
				AbilitySpec->DynamicAbilityTags.AddTag(GameplayTags.Abilities_Status_Equipped);
			}
			MarkAbilitySpecDirty(*AbilitySpec);
		}
		ClientEquipAbility(AbilityTag, GameplayTags.Abilities_Status_Equipped, Slot, PrevSlot);
	}
}

//This function informs the widget controller that tags have changed
void UMayhemAbilitySystemComponent::ClientEquipAbility(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot)
{
	AbilityEquippedDelegate.Broadcast(AbilityTag, Status, Slot, PreviousSlot);
}

bool UMayhemAbilitySystemComponent::GetDescriptionsByAbilityTag(const FGameplayTag& AbilityTag, FString& OutDescription, FString& OutNextLevelDescription)
{
	if (const FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag))
	{
		if (UMayhemGameplayAbilityBase* MayhemAbility = Cast<UMayhemGameplayAbilityBase>(AbilitySpec->Ability))
		{
			OutDescription = MayhemAbility->GetDescription(AbilitySpec->Level);
			OutNextLevelDescription = MayhemAbility->GetNextLevelDescription(AbilitySpec->Level + 1);
			return true;
		}
	}

	//No ability found - give it locked text
	const UAbilityInfo* AbilityInfo = UMayhemAbilitySystemBPLibrary::GetAbilityInfo(GetAvatarActor());
	//If tag is invalid or is abilities_none then description should be empty string
	if (!AbilityTag.IsValid() || AbilityTag.MatchesTagExact(FMayhemGameplayTags::Get().Abilities_None))
	{
		OutDescription = FString();
	}
	else
	{
		OutDescription = UMayhemGameplayAbilityBase::GetLockedDescription(AbilityInfo->FindAbilityInfoForTag(AbilityTag).LevelRequirement);
	}
	OutNextLevelDescription = FString();
	return false;
}

void UMayhemAbilitySystemComponent::ClearSlot(FGameplayAbilitySpec* Spec)
{
	const FGameplayTag Slot = GetInputTagFromSpec(*Spec);
	Spec->DynamicAbilityTags.RemoveTag(Slot);
	MarkAbilitySpecDirty(*Spec);
}

//Loop through abilities and clear the slot an ability has
void UMayhemAbilitySystemComponent::ClearAbilitiesOfSlot(const FGameplayTag& Slot)
{
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		if (AbilityHasSlot(&Spec, Slot))
		{
			ClearSlot(&Spec);
		}
	}
}

//This function checks if an ability has an equipped, slot returning true if so
bool UMayhemAbilitySystemComponent::AbilityHasSlot(FGameplayAbilitySpec* Spec, const FGameplayTag& Slot)
{
	for (FGameplayTag Tag : Spec->DynamicAbilityTags)
	{
		if (Tag.MatchesTagExact(Slot)) return true;
	}
	return false;
}

void UMayhemAbilitySystemComponent::GetDescriptionByAbilityTag(const FGameplayTag& AbilityTag, FString& OutTitle, FString& OutDescription)
{
	OutTitle = FString();
	OutDescription = FString();
	if (const FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag))
	{
		// Handle damage abilities
		if (UMayhemDamageGameplayAbility* MayhemAbility = Cast<UMayhemDamageGameplayAbility>(AbilitySpec->Ability))
		{
			OutTitle = FString::Printf(TEXT("<Title>%s</>"), *MayhemAbility->AbilityDescription.Title);

			const int32 AbilityLevel = AbilitySpec->Level;
			const int32 Damage = MayhemAbility->GetDamageAtLevel(); // Refactor GetDamageAtLevel to take an input level

			OutDescription = FString::Printf(TEXT(
				"<Small>Level: </><Level>%d</>\n"
				"<Small>Cost: </><Cost>%.1f</>\n"
				"<Small>Cooldown: </><Cooldown>%.1f</>\n"
				"<Small>Fire Damage: </><Damage>%d</>\n"
				"<Default>%s</>"
				),
				AbilityLevel,
				MayhemAbility->GetCost(AbilityLevel),
				MayhemAbility->GetCooldown(AbilityLevel),
				Damage,
				*MayhemAbility->AbilityDescription.Description);
		}
		// Handle passive abilities
		if (UMayhemPassiveAbility* MayhemPassiveAbility = Cast<UMayhemPassiveAbility>(AbilitySpec->Ability))
		{
			OutTitle = FString::Printf(TEXT("<Title>%s</>"), *MayhemPassiveAbility->AbilityDescription.Title);
			const int32 AbilityLevel = AbilitySpec->Level;
			OutDescription = FString::Printf(TEXT(
				"<Small>Level: </><Level>%d</>\n"
				"<Default>%s</>"
			),
			AbilityLevel,
			*MayhemPassiveAbility->AbilityDescription.Description);

			//For some reason casting to UMayhemPassiveAbility results in actor info being littered with nullptrs.
			//However, using delegates will cause the correct instance with populated pointers to be accessed.
			//Will need to do some research down the line as to why this is the case (apparently actor info can transiently empty out)
			//For now, this solution involves broadcasting a simple delegate requesting effect info and then waiting for a broadcast back
			//with the relevant info that will be used for converting the description string into a value populated one.
			TArray<float> Magnitudes;
			RequestEffectInfoDelegate.ExecuteIfBound(Magnitudes); //This delegate takes a pass by ref array to be populated

			for (int32 i = 0; i < Magnitudes.Num(); i++)
			{
				const int32 PercentMultiplier = Magnitudes[i] < 1 ? 100 : 1; // Handle scenario where percentages are in decimal format (eg. 0.9 - This should be 90%)
				const FString InStringSearch = FString::Printf(TEXT("$D%d"), i);
				const FString InStringReplace = FString::Printf(TEXT("%.0f"), Magnitudes[i] * PercentMultiplier);
				OutDescription.ReplaceInline(*InStringSearch, *InStringReplace);
			}
		}
	}
}

void UMayhemAbilitySystemComponent::GrantNewAbility(TSubclassOf<UGameplayAbility> AbilityToGive, const FGameplayTag& AbilityTag, float Level)
{
	//1. Grant the ability
	FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityToGive, Level);
	AbilitySpec.DynamicAbilityTags.AddTag(FMayhemGameplayTags::Get().Abilities_Status_Unlocked);
	GiveAbility(AbilitySpec);
	MarkAbilitySpecDirty(AbilitySpec);

	//2. Broadcast the new ability information to relevant widgets
	ClientUpdateAbilityStatus(AbilityTag, FMayhemGameplayTags::Get().Abilities_Status_Unlocked, Level);
}

void UMayhemAbilitySystemComponent::GrantNewPerk(TSubclassOf<UGameplayAbility> PerkToGive, const FGameplayTag& PerkTag, const FPackagedCardData& InCardData, float Level)
{
	FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(PerkToGive, Level);
	AbilitySpec.DynamicAbilityTags.AddTag(FMayhemGameplayTags::Get().Abilities_Status_Equipped); //Not sure we actually need an 'unlocked' state for perks. You just have them
	GiveAbilityAndActivateOnce(AbilitySpec);
	MarkAbilitySpecDirty(AbilitySpec);
	ClientUpdateAbilityStatus(PerkTag, FMayhemGameplayTags::Get().Abilities_Status_Equipped, Level);

	//After ability is applied, retrieve the passive card version and set the card data
	if (FGameplayAbilitySpec* NewAbilitySpec = GetSpecFromAbilityTag(PerkTag))
	{
		if (UMayhemPassiveAbilityCard* PassiveAbility = Cast<UMayhemPassiveAbilityCard>(NewAbilitySpec->Ability))
		{
			PassiveAbility->SetCardData(InCardData);
		}
	}
}

void UMayhemAbilitySystemComponent::UpgradePerk(TSubclassOf<UGameplayAbility> PerkToGive, const FGameplayTag& PerkTag, float Level)
{
	bool bAbilityEnded = false;
	int32 NewLevel;
	FPackagedCardData PackagedCardData;

	if (FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(PerkTag))
	{
		if (UMayhemPassiveAbilityCard* PassiveAbility = Cast<UMayhemPassiveAbilityCard>(AbilitySpec->Ability))
		{
			if (Level < PassiveAbility->GetMaxLevel())
			{
				NewLevel = FMath::Clamp(AbilitySpec->Level + Level, 1.f, PassiveAbility->GetMaxLevel());

				PackagedCardData = PassiveAbility->GetCardData(); //Make sure to get the CURRENT card data of the ability to be ended so it is persisted.
				DeactivatePassiveAbility.Broadcast(PerkTag); //Broadcast to the passive ability listener to end ability and remove gameplay effect
				bAbilityEnded = true;
			}
		}
	}

	//If we successfully ended the ability then re-apply it with the new level
	if (bAbilityEnded)
	{
		GrantNewPerk(PerkToGive, PerkTag, PackagedCardData, NewLevel); //Jan 26, 2025 - PackagedCardData added in.
	}
}

//This function will attempt to remove a perk by tag and will return true if it does so. Otherwise it will return false. Caller is responsible for determining what to do with the bool
bool UMayhemAbilitySystemComponent::RemovePerkByTag(const FGameplayTag& PerkToRemove)
{
	if (FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(PerkToRemove))
	{
		if (UMayhemPassiveAbilityCard* PassiveAbility = Cast<UMayhemPassiveAbilityCard>(AbilitySpec->Ability))
		{
			DeactivatePassiveAbility.Broadcast(PerkToRemove); //Broadcast to the passive ability listener to end ability and remove gameplay effect
			MarkAbilitySpecDirty(*AbilitySpec); //Not actually sure if I have to mark spec dirty if I'm actually removing the ability
			ClientUpdateAbilityStatus(PerkToRemove, FMayhemGameplayTags::Get().Abilities_Status_None, 1);
			return true;
		}
	}

	return false;
}

void UMayhemAbilitySystemComponent::AddToXPModifiers(float InXPModifier)
{
	const TArray<FGameplayAbilitySpec> Abilities = GetActivatableAbilities();

	for (const FGameplayAbilitySpec& AbilitySpec : Abilities)
	{
		if (UMayhemGameplayAbilityBase* GABase = Cast<UMayhemGameplayAbilityBase>(AbilitySpec.Ability.Get()))
		{
			GABase->AddToXPModifier(InXPModifier);
		}
	}
}

void UMayhemAbilitySystemComponent::AddToMaxLevelCap(const FGameplayTag& AbilityTag, float InCapRaiseAmount)
{
	const TArray<FGameplayAbilitySpec> Abilities = GetActivatableAbilities();

	for (const FGameplayAbilitySpec& AbilitySpec : Abilities)
	{
		if (UMayhemGameplayAbilityBase* GABase = Cast<UMayhemGameplayAbilityBase>(AbilitySpec.Ability.Get()))
		{
			if (GABase->AbilityTags.HasTag(AbilityTag))
			{
				GABase->AddToMaxLevel(InCapRaiseAmount);
				return;
			}
		}
	}
}

void UMayhemAbilitySystemComponent::AddToMaxLevelCaps(float InCapRaiseAmount)
{
	const TArray<FGameplayAbilitySpec> Abilities = GetActivatableAbilities();

	for (const FGameplayAbilitySpec& AbilitySpec : Abilities)
	{
		if (UMayhemGameplayAbilityBase* GABase = Cast<UMayhemGameplayAbilityBase>(AbilitySpec.Ability.Get()))
		{
			GABase->AddToMaxLevel(InCapRaiseAmount);
		}
	}
}

bool UMayhemAbilitySystemComponent::HasAbility(const FGameplayTag& AbilityTag)
{
	const TArray<FGameplayAbilitySpec> Abilities = GetActivatableAbilities();

	for (const FGameplayAbilitySpec& AbilitySpec : Abilities)
	{
		if (UMayhemGameplayAbilityBase* GABase = Cast<UMayhemGameplayAbilityBase>(AbilitySpec.Ability.Get()))
		{
			if (GABase->AbilityTags.HasTag(AbilityTag)) return true;
		}
	}

	return false;
}

//Currently this function is a trace effect to indicate an effect was applied. Can be extended to add more trace functionality
void UMayhemAbilitySystemComponent::EffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle)
{
	//GEngine->AddOnScreenDebugMessage(1, 8.f, FColor::Blue, FString("Effect Applied!")); //Note: Left off at 6.7
}

//This function broadcasts ability status to clients
void UMayhemAbilitySystemComponent::ClientUpdateAbilityStatus_Implementation(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel)
{
	AbilityStatusChangedDelegate.Broadcast(AbilityTag, StatusTag, AbilityLevel);
}
