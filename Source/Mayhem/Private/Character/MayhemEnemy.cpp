// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MayhemEnemy.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Components/WidgetComponent.h"
#include "UI/Widget/MayhemUserWidget.h"
#include "MayhemGameplayTags.h"
#include "GameFramework/CharacterMovementComponent.h"

AMayhemEnemy::AMayhemEnemy()
{
	AbilitySystemComponent = CreateDefaultSubobject<UMayhemAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);

	AttributeSet = CreateDefaultSubobject<UMayhemAttributeSet>("AttributeSet");

	HealthBar = CreateDefaultSubobject<UWidgetComponent>("HealthBar");
	HealthBar->SetupAttachment(GetRootComponent());
}

void AMayhemEnemy::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	InitAbilityActorInfo();
	UMayhemAbilitySystemBPLibrary::GiveStartupAbilities(this, AbilitySystemComponent);

	//Set the widget controller
	if (UMayhemUserWidget* MayhemUserWidget = Cast<UMayhemUserWidget>(HealthBar->GetUserWidgetObject()))
	{
		MayhemUserWidget->SetWidgetController(this);
	}

	//Bind delegate callbacks
	if (const UMayhemAttributeSet* MayhemAS = Cast<UMayhemAttributeSet>(AttributeSet))
	{
		//Listen for health changes
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MayhemAS->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnHealthChanged.Broadcast(Data.NewValue);
			}
		);
		//Listen for max health changes
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MayhemAS->GetMaxHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxHealthChanged.Broadcast(Data.NewValue);
			}
		);

		//Register a listener for a hit react gameplay tag being added/removed. This enables gameplay logic in response.
		AbilitySystemComponent->RegisterGameplayTagEvent(FMayhemGameplayTags::Get().Effects_HitReact, EGameplayTagEventType::NewOrRemoved).AddUObject(
			this,
			&AMayhemEnemy::HitReactTagChanged
		);

		//Broadcast initial values - Note: this might not be relevant since the BP library class sets initial values based on curve table.
		OnHealthChanged.Broadcast(MayhemAS->GetHealth());
		OnMaxHealthChanged.Broadcast(MayhemAS->GetMaxHealth());
	}
}

void AMayhemEnemy::InitAbilityActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UMayhemAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();

	InitializeCoreAttributes();
}

void AMayhemEnemy::InitializeCoreAttributes() const
{
	UMayhemAbilitySystemBPLibrary::InitializeDefaultAttributes(this, CharacterClass, Level, AbilitySystemComponent);
}

void AMayhemEnemy::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bHitReacting = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;
}

void AMayhemEnemy::Die()
{
	SetLifeSpan(LifeSpan);
	Super::Die();
}
