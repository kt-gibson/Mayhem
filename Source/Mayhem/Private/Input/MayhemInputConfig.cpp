// Fill out your copyright notice in the Description page of Project Settings.


#include "Input/MayhemInputConfig.h"

const UInputAction* UMayhemInputConfig::FindAbilityInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
	for (const FMayhemInputAction& Action : AbilityInputActions)
	{
		if (Action.InputAction && Action.InputTag == InputTag)
		{
			return Action.InputAction;
		}
	}

	if (bLogNotFound)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't find ability input action for input tag [%s], on input config [%s]"), *InputTag.ToString(), *GetNameSafe(this));
	}

	return nullptr;
}
