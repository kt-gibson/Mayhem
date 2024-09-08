// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/MayhemPlayerState.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "Net/UnrealNetwork.h"
//#include "AbilitySystem/Data/LootTable.h"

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
	DOREPLIFETIME(AMayhemPlayerState, XP);
	DOREPLIFETIME(AMayhemPlayerState, SpellPoints);
}

//This function is overridden from IAbilitySystemInterface and simply returns the ASC
UAbilitySystemComponent* AMayhemPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AMayhemPlayerState::AddToXP(int32 InXP)
{
	XP += InXP;
	OnXPChangedDelegate.Broadcast(XP);
}

void AMayhemPlayerState::AddToSpellXP(int32 InSpellXP)
{
	if (UMayhemAbilitySystemComponent* MayhemASC = Cast<UMayhemAbilitySystemComponent>(AbilitySystemComponent))
	{
		MayhemASC->AddToSpellXP(InSpellXP, SpellLevelUpInfo);
	}
}

void AMayhemPlayerState::AddToLevel(int32 InLevel)
{
	Level += InLevel;
	OnLevelChangedDelegate.Broadcast(Level, true);
}

void AMayhemPlayerState::AddToSpellPoints(int32 InPoints)
{
	SpellPoints += InPoints;
	OnSpellPointsChangedDelegate.Broadcast(SpellPoints);
}

void AMayhemPlayerState::SetXP(int32 InXP)
{
	XP = InXP;
	OnXPChangedDelegate.Broadcast(XP);
}

void AMayhemPlayerState::SetLevel(int32 InLevel)
{
	Level = InLevel;
	OnLevelChangedDelegate.Broadcast(Level, false);
}

void AMayhemPlayerState::SetSpellPoints(int32 InPoints)
{
	SpellPoints = InPoints;
	OnSpellPointsChangedDelegate.Broadcast(SpellPoints);
}

void AMayhemPlayerState::OnRep_Level(int32 OldLevel)
{
	OnLevelChangedDelegate.Broadcast(Level, true);
}

void AMayhemPlayerState::OnRep_XP(int32 OldXP)
{
	OnXPChangedDelegate.Broadcast(XP);
}

void AMayhemPlayerState::OnRep_SpellPoints(int32 OldSpellPoints)
{
	OnSpellPointsChangedDelegate.Broadcast(SpellPoints);
}
