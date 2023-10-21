// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/MayhemGameplayAbilityBase.h"
#include "Mayhem/MayhemLogChannels.h"
#include "MayhemGameplayTags.h"

//This function will register the ability system to the deledate found in ASC. It is call by AFireMage::InitAbilityActorInfo()
void UMayhemAbilitySystemComponent::AbilityActorInfoSet()
{
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UMayhemAbilitySystemComponent::EffectApplied); // Bind this function to the delegate in ability system component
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
		GiveAbilityAndActivateOnce(AbilitySpec);
	}
}

//This function tries to activate an ability if the associated input is held. It serves as an input component handler
void UMayhemAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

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

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities()) //Get all abilities that can be activated
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputReleased(AbilitySpec); //This sets a bool on the spec that the input is being released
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

//Currently this function is a trace effect to indicate an effect was applied. Can be extended to add more trace functionality
void UMayhemAbilitySystemComponent::EffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle)
{
	//GEngine->AddOnScreenDebugMessage(1, 8.f, FColor::Blue, FString("Effect Applied!")); //Note: Left off at 6.7
}
