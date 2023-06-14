// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/MayhemGameplayAbilityBase.h"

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
			GiveAbility(AbilitySpec);
		}
		//GiveAbilityAndActivateOnce(AbilitySpec);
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

//Currently this function is a trace effect to indicate an effect was applied. Can be extended to add more trace functionality
void UMayhemAbilitySystemComponent::EffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle)
{
	GEngine->AddOnScreenDebugMessage(1, 8.f, FColor::Blue, FString("Effect Applied!")); //Note: Left off at 6.7
}
