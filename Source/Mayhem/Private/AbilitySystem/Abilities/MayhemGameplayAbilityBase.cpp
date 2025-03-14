// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MayhemGameplayAbilityBase.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "MayhemGameplayTags.h"

FString UMayhemGameplayAbilityBase::GetDescription(int32 Level)
{
	// L"" gives a wide format string
	return FString::Printf(TEXT("<Default>%s, </><Level>%d</>"), L"Default Ability Name - LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum LoremIpsum ", Level);
}

FString UMayhemGameplayAbilityBase::GetNextLevelDescription(int32 Level)
{
	return FString::Printf(TEXT("<Default>Next Level: </><Level>%d</> \n<Default>Causes much more damage.</>"), Level);
}

FString UMayhemGameplayAbilityBase::GetLockedDescription(int32 Level)
{
	return FString::Printf(TEXT("<Default>Spell locked until level: %d</>"), Level);
}

bool UMayhemGameplayAbilityBase::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	//There is a very small window where activation of one ability can desync ending of another, causing the ability to be 'stuck'
	//in an activated state. The below logic is meant to be a fix for this where it will check for any stuck abilities and end them.
	const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get();

	if (UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get())
	{
		// Retrieve all active abilities
		TArray<FGameplayAbilitySpec*> ActiveAbilities;
		ASC->GetActivatableGameplayAbilitySpecsByAllMatchingTags(FGameplayTagContainer(), ActiveAbilities, false);

		for (FGameplayAbilitySpec* Spec : ActiveAbilities)
		{
			UGameplayAbility* ActiveAbility = Spec->Ability;
			if (!ActiveAbility) continue; //No need to bother evaluating a nullptr ability

			// Check if the ability is currently active
			if (ActiveAbility->IsActive())
			{
				// Ensure it's an 'Offensive' ability before force-ending
				if (!ActiveAbility->AbilityTags.HasTag(FGameplayTag::RequestGameplayTag("Abilities.Passive"))) //this might not be 100% correct way to get gameplaytag
				{
					ASC->CancelAbility(ActiveAbility);
				}
			}
		}
	}

	// Call parent implementation to check normal activation rules
	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

//This function overrides OnAvatarSet and is used to activate abilities when granted if the flag is set in BP
/*void UMayhemGameplayAbilityBase::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);

	if (bActivateAbilityOnGranted)
	{
		ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle, false);
	}
}*/

//Get the cost of an ability at a given level, if possible
float UMayhemGameplayAbilityBase::GetCost(float InLevel) const
{
	float Cost = 0.f;
	if (const UGameplayEffect* CostEffect = GetCostGameplayEffect())
	{
		//Loop through gameplay effect modifiers to see if there is a modifier to resource cost
		for (FGameplayModifierInfo Mod : CostEffect->Modifiers)
		{
			if (Mod.Attribute == UMayhemAttributeSet::GetChaosAttribute())
			{
				Mod.ModifierMagnitude.GetStaticMagnitudeIfPossible(InLevel, Cost);
				break;
			}
		}
	}
	return Cost;
}

//Get the cooldown of an ability at a given level, if possible
float UMayhemGameplayAbilityBase::GetCooldown(float InLevel) const
{
	float Cooldown = 0.f;
	if (const UGameplayEffect* CooldownEffect = GetCooldownGameplayEffect())
	{
		CooldownEffect->DurationMagnitude.GetStaticMagnitudeIfPossible(InLevel, Cooldown);
	}
	return Cooldown;
}

void UMayhemGameplayAbilityBase::AddToCurrentXP(int32 InXP)
{
	CurrentXP += InXP;
}

void UMayhemGameplayAbilityBase::AddToCurrentLevel(int32 InLevel)
{
	CurrentLevel += InLevel;
}

void UMayhemGameplayAbilityBase::AddToMaxLevel(int32 InLevel)
{
	MaxLevel += InLevel;
	MaxLevel = FMath::Clamp(MaxLevel, 1.f, MaxLevelCap);
}

void UMayhemGameplayAbilityBase::AddToXPModifier(float InModifier)
{
	XPModifier += InModifier;
}
