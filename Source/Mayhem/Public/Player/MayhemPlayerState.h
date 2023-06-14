// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "MayhemPlayerState.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;

/**
 *	AMayhemPlayerState
 * 
 *	This class allows the player class to interface with ASC and retrieve an attribute set that is defined in blueprint
 * 
 */
UCLASS()
class MAYHEM_API AMayhemPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AMayhemPlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override; // MUST override this function when inheriting from IAbilitySystemInterface
	UAttributeSet* GetAttributeSet() const { return AttributeSet; } //This function returns the attribute set that is defined in blueprint

protected:
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;

};
