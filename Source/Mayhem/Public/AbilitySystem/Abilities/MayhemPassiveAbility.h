// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MayhemGameplayAbilityBase.h"
#include "MayhemPassiveAbility.generated.h"

class UGameplayEffect;

/**
 *	UMayhemPassiveAbility
 *	
 *	This class houses the relevant logic associated with passive gameplay abilities that will always be active once unlocked.
 */
UCLASS()
class MAYHEM_API UMayhemPassiveAbility : public UMayhemGameplayAbilityBase
{
	GENERATED_BODY()
	
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	void ReceiveDeactivate(const FGameplayTag& AbilityTag);
	TArray<float> GetPassiveMagnitudes(const FGameplayTag& AbilityTag);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effects")
	TSubclassOf<UGameplayEffect> GameplayEffectClass;

	FActiveGameplayEffectHandle StoredActiveEffectHandle;

};
