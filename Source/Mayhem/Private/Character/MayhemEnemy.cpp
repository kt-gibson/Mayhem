// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MayhemEnemy.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/MayhemAttributeSet.h"

AMayhemEnemy::AMayhemEnemy()
{
	AbilitySystemComponent = CreateDefaultSubobject<UMayhemAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);

	AttributeSet = CreateDefaultSubobject<UMayhemAttributeSet>("AttributeSet");
}

void AMayhemEnemy::BeginPlay()
{
	Super::BeginPlay();
	InitAbilityActorInfo();
}

void AMayhemEnemy::InitAbilityActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UMayhemAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();

	InitializeCoreAttributes();
}
