// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MayhemEnemy.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Components/WidgetComponent.h"
#include "UI/Widget/MayhemUserWidget.h"
#include "MayhemGameplayTags.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AI/MayhemAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AbilitySystem/Abilities/MayhemMeleeAttack.h"
#include "Components/BoxComponent.h"
//#include "Character/FireMage.h"

AMayhemEnemy::AMayhemEnemy()
{
	AbilitySystemComponent = CreateDefaultSubobject<UMayhemAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);

	//Disable these for smoother character rotation
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = true;

	AttributeSet = CreateDefaultSubobject<UMayhemAttributeSet>("AttributeSet");

	HealthBar = CreateDefaultSubobject<UWidgetComponent>("HealthBar");
	HealthBar->SetupAttachment(GetRootComponent());
}

void AMayhemEnemy::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!HasAuthority()) return; //AI is always controlled on the server. Mostly irrelevant in this SP project but might be relevant later
	MayhemAIController = Cast<AMayhemAIController>(NewController);

	MayhemAIController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	MayhemAIController->RunBehaviorTree(BehaviorTree);
	MayhemAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), false);
	MayhemAIController->GetBlackboardComponent()->SetValueAsBool(FName("RangedAttacker"), CharacterClass == ECharacterClass::FireMage); //Note - refactor once more AI classes are added. Keep in mind BP settings!
}

void AMayhemEnemy::BeginPlay()
{
	Super::BeginPlay();
	//GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	InitAbilityActorInfo();
	UMayhemAbilitySystemBPLibrary::GiveStartupAbilities(this, AbilitySystemComponent, CharacterClass);
	//WeaponBox->OnComponentBeginOverlap.AddDynamic(this, &AMayhemEnemy::OnBoxOverlap);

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
	ApplyRealmEffects(); //Take any effects gathered through the realm gate TCG system and apply them to enemies
}

void AMayhemEnemy::InitializeCoreAttributes() const
{
	UMayhemAbilitySystemBPLibrary::InitializeDefaultAttributes(this, CharacterClass, Level, AbilitySystemComponent);
}

//This function overrides 
/*void AMayhemEnemy::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	GEngine->AddOnScreenDebugMessage(2, 2.f, FColor::Blue, FString("BOX OVERLAP DETECTED - ENEMY CHARACTER"));
	//Include the melee attack header and use the function there to apply damage - the delegate bind was clever but not workable since GAs don't have begin play
	AActor* SourceAvatarActor = AbilitySystemComponent->GetAvatarActor();

	if (SourceAvatarActor == OtherActor) return;

	if (!UMayhemAbilitySystemBPLibrary::IsNotFriend(SourceAvatarActor, OtherActor)) return;

	//UMayhemMeleeAttack* MeleeAttack = NewObject<UMayhemMeleeAttack>();
	//MeleeAttack->HandleMeleeHit(SourceAvatarActor, OtherActor);
	//Basically what needs to happen is that code needs to create a damage effect param struct and use it to apply damage
}*/

void AMayhemEnemy::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bHitReacting = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;
	MayhemAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), bHitReacting);
}

void AMayhemEnemy::Die(const FVector& DeathImpulse)
{
	//Decrement the engaged target count for music tempo purposes
	//CombatTarget->IncrementEngageCount(-1);

	SetLifeSpan(LifeSpan);
	if (MayhemAIController)
	{
		MayhemAIController->GetBlackboardComponent()->SetValueAsBool(FName("Dead"), true);
	}
	Super::Die(DeathImpulse);
}

void AMayhemEnemy::SetCombatTarget_Implementation(AActor* InCombatTarget)
{
	CombatTarget = InCombatTarget;
	//Increment the engaged target count for music tempo purposes
	//CombatTarget->IncrementEngageCount(1);
}

AActor* AMayhemEnemy::GetCombatTarget_Implementation() const
{
	return CombatTarget;
}

int32 AMayhemEnemy::GetPlayerLevel_Implementation()
{
	return Level;
}

void AMayhemEnemy::SetMovementSpeed_Implementation(ESpeed Speed)
{
	switch (Speed)
	{
		case ESpeed::Idle:
			GetCharacterMovement()->MaxWalkSpeed = 0.f;
			break;

		case ESpeed::Walk:
			GetCharacterMovement()->MaxWalkSpeed = 100.f;
			break;

		case ESpeed::Run:
			GetCharacterMovement()->MaxWalkSpeed = 300.f;
			break;
	}
}

void AMayhemEnemy::GetIdealRange_Implementation(float& AttackRadius, float& DefendRadius)
{
	AttackRadius = DefaultAttackRadius;
	DefendRadius = DefaultDefendRadius;
}

void AMayhemEnemy::SetPointOfInterest_Implementation(FVector InPointOfInterest)
{
	PointOfInterest = InPointOfInterest;
}

FVector AMayhemEnemy::GetPointOfInterest_Implementation() const
{
	return PointOfInterest;
}
