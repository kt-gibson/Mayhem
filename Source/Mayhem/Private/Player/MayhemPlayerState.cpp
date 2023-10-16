// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/MayhemPlayerState.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "Net/UnrealNetwork.h"

AMayhemPlayerState::AMayhemPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UMayhemAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Full); //This is a SP game so FULL is acceptable. Refactor later if MP becomes in scope

	AttributeSet = CreateDefaultSubobject<UMayhemAttributeSet>("AttributeSet");
}

void AMayhemPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMayhemPlayerState, Level); //Register level var as replicated
}

//This function is overridden from IAbilitySystemInterface and simply returns the ASC
UAbilitySystemComponent* AMayhemPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AMayhemPlayerState::OnRep_Level(int32 OldLevel)
{

}
