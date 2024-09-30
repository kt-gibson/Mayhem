// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MayhemPassiveAbility.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"

void UMayhemPassiveAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// If able to retrieve the ASC, bind the deactivate delegate to the ReceiveDeactivate function
	if (UMayhemAbilitySystemComponent* MayhemASC = Cast<UMayhemAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo())))
	{
		//Apply the infinite gameplay effect to self
		check(GameplayEffectClass);
		FGameplayEffectContextHandle EffectContextHandle = MayhemASC->MakeEffectContext(); //Creates a struct wrapper for an effect context
		EffectContextHandle.AddSourceObject(this); //Add a source object for the effect
		const FGameplayEffectSpecHandle EffectSpecHandle = MayhemASC->MakeOutgoingSpec(GameplayEffectClass, GetAbilityLevel(), EffectContextHandle);
		const FActiveGameplayEffectHandle ActiveEffectHandle = MayhemASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());

		StoredActiveEffectHandle = ActiveEffectHandle;

		//Bind the delegate
		MayhemASC->DeactivatePassiveAbility.AddUObject(this, &UMayhemPassiveAbility::ReceiveDeactivate);
	}
}

// This function is called by delegate FDeactivatePassiveAbility in Mayhem ASC. It will deactivate the passive when called
void UMayhemPassiveAbility::ReceiveDeactivate(const FGameplayTag& AbilityTag)
{
	if (AbilityTags.HasTagExact(AbilityTag))
	{
		//Possible TODO: Remove the GE applied when ability is activated
		if (UMayhemAbilitySystemComponent* MayhemASC = Cast<UMayhemAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo())))
		{
			MayhemASC->RemoveActiveGameplayEffect(StoredActiveEffectHandle);
		}

		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
	}
}

TArray<float> UMayhemPassiveAbility::GetPassiveMagnitudes(const FGameplayTag& AbilityTag)
{
	TArray<float> Magnitudes;
	AActor* Actor = GetAvatarActorFromActorInfo();

	if (AbilityTags.HasTagExact(AbilityTag))
	{
		if (UMayhemAbilitySystemComponent* MayhemASC = Cast<UMayhemAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo())))
		{
			TArray<FModifierSpec> ModifierSpec = MayhemASC->GetActiveGameplayEffect(StoredActiveEffectHandle)->Spec.Modifiers;

			for (int32 i = 0; i < ModifierSpec.Num(); i++)
			{
				Magnitudes.Add(ModifierSpec[i].GetEvaluatedMagnitude());
			}
		}
	}
	
	return Magnitudes;
}
