// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/FireMage.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Input/MayhemInputComponent.h" //Used for ability input
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/MayhemPlayerState.h"
#include "Player/MayhemPlayerController.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "UI/HUD/MayhemHUD.h"
#include "AbilitySystem/Data/LevelUpInfo.h"
#include "Mayhem/MayhemGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Game/LoadScreenSaveGame.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Character/MayhemEnemy.h"

AFireMage::AFireMage()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());

	GetMesh()->SetupAttachment(FirstPersonCamera);

	CharacterClass = ECharacterClass::FireMage;
}

void AFireMage::Tick(float DeltaTime)
{

}

void AFireMage::BeginPlay()
{
	Super::BeginPlay();
	check(MageContext); //Crash the game if inputs aren't found. This is a fatal error

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		check(Subsystem);
		Subsystem->AddMappingContext(MageContext, 0);
	}

	Tags.Add(FName("Player")); //Don't do this in constructor. It's too early. Set the player tag so that projectiles fired don't impact itself on spawn
}

//This function is used to provide a reasonable access point where abilities can be initialized. It's usually too early to do in the constructor or begin play so this is mainly a safety function.
void AFireMage::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	//Init ability actor info for the server
	InitAbilityActorInfo();
	LoadProgress();
	//Todo: Load Abilities from disk
	//AddCharacterAbilities(); //Add abilities to character from the startup abilities array

	if (AMayhemGameModeBase* MayhemGameMode = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(this)))
	{
		MayhemGameMode->LoadWorldState(GetWorld());
	}
}

void AFireMage::LoadProgress()
{
	AMayhemGameModeBase* MayhemGameMode = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(this));
	if (MayhemGameMode)
	{
		ULoadScreenSaveGame* SaveData = MayhemGameMode->RetrieveInGameSaveData();
		//if (SaveData == nullptr) return; // This is what's causing test levels to break. SaveData isn't captured for PIE sessions

		if (SaveData == nullptr || SaveData->bFirstTimeLoadIn)
		{
			InitializeCoreAttributes();
			AddCharacterAbilities();
		}
		else
		{
			if (UMayhemAbilitySystemComponent* MayhemASC = Cast<UMayhemAbilitySystemComponent>(AbilitySystemComponent))
			{
				MayhemASC->AddCharacterAbilitiesFromSaveData(SaveData);
			}

			if (AMayhemPlayerState* MayhemPlayerState = Cast<AMayhemPlayerState>(GetPlayerState()))
			{
				MayhemPlayerState->SetLevel(SaveData->PlayerLevel);
				MayhemPlayerState->SetXP(SaveData->XP);
				MayhemPlayerState->SetSpellPoints(SaveData->SpellPoints);
			}

			UMayhemAbilitySystemBPLibrary::InitializeDefaultAttributesFromSaveData(this, AbilitySystemComponent, SaveData);
		}
	}
}

//This function ensures replication occurs on clients. This is future proofing in case MP becomes in scope for project.
void AFireMage::OnRep_PlayerState()
{
	//Init ability actor info for the client
	InitAbilityActorInfo();
}

//This function initializes the ability system component and attribute set for the player character
//This function also builds the HUD components by calling the MayhemHUD class
void AFireMage::InitAbilityActorInfo()
{
	AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState); //This state should exist
	MayhemPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(MayhemPlayerState, this);
	Cast<UMayhemAbilitySystemComponent>(MayhemPlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet(); //This is set up in such a manor that we can now bind to delegates without worrying that things haven't loaded yet
	//Initialize the player character abilities/attributes
	AbilitySystemComponent = MayhemPlayerState->GetAbilitySystemComponent();
	AttributeSet = MayhemPlayerState->GetAttributeSet();

	//InitializeCoreAttributes(); //Removed here as PossessedBy will load them from disk

	//Init the HUD
	//Note - The course I'm referencing has a player controller class that I have not implemented. Going to call the controller directly and ASSUME that it's set by this point for the character
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (AMayhemHUD* MayhemHUD = Cast<AMayhemHUD>(PlayerController->GetHUD()))
		{
			MayhemHUD->InitOverlay(MayhemPlayerState, AbilitySystemComponent, AttributeSet);
		}
	}
}

UMayhemAbilitySystemComponent* AFireMage::GetASC()
{
	if (MayhemAbilitySystemComponent == nullptr)
	{
		MayhemAbilitySystemComponent = Cast<UMayhemAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetController()->GetPawn<APawn>()));
	}

	return MayhemAbilitySystemComponent;
}

//This function handles single press actions
void AFireMage::AbilityInputTagPressed(FGameplayTag InputTag)
{
	//GEngine->AddOnScreenDebugMessage(1, 3.f, FColor::Red, *InputTag.ToString());
	if (GetASC() == nullptr) return; //Note - can refactor this to one liner if GetASC then one line code
	GetASC()->AbilityInputTagPressed(InputTag);
}

//This function handles input released
void AFireMage::AbilityInputTagReleased(FGameplayTag InputTag)
{
	//GEngine->AddOnScreenDebugMessage(2, 3.f, FColor::Blue, *InputTag.ToString());
	if (GetASC() == nullptr) return;
	GetASC()->AbilityInputTagReleased(InputTag);
}

//This function handles input being held
void AFireMage::AbilityInputTagHeld(FGameplayTag InputTag)
{
	//GEngine->AddOnScreenDebugMessage(3, 3.f, FColor::Green, *InputTag.ToString());
	if (GetASC() == nullptr) return;
	//GEngine->AddOnScreenDebugMessage(3, 3.f, FColor::Green, *InputTag.ToString());
	GetASC()->AbilityInputTagHeld(InputTag);
}

//This function binds enhanced input events to delegates
void AFireMage::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	//if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	//{
	//	EnhancedInputComponent->BindAction(MovementAction, ETriggerEvent::Triggered, this, &AFireMage::Move);
	//	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFireMage::Look);
	//	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AFireMage::Jump);
	//}

	//This is applying ability input handling - may need to extract into player controller
	UMayhemInputComponent* MayhemInputComponent = CastChecked<UMayhemInputComponent>(PlayerInputComponent);
	MayhemInputComponent->BindAction(MovementAction, ETriggerEvent::Triggered, this, &AFireMage::Move);
	MayhemInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFireMage::Look);
	MayhemInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AFireMage::Jump);
	MayhemInputComponent->BindAbilityActions(InputConfig, this, &AFireMage::AbilityInputTagPressed, &AFireMage::AbilityInputTagReleased, &AFireMage::AbilityInputTagHeld);
}

void AFireMage::Move(const FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();
	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	AddMovementInput(ForwardDirection, InputAxisVector.Y);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	AddMovementInput(RightDirection, InputAxisVector.X);
}

void AFireMage::Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();
	AddControllerPitchInput(LookAxisVector.Y);
	AddControllerYawInput(LookAxisVector.X);
}

void AFireMage::Jump()
{
	Super::Jump();
}

/*void AFireMage::IncrementEngageCount(int32 Amount)
{
	EngagedEnemyCount += Amount;

	//Resolve the potential tempo change and broadcast
	const int32 Tempo = FMath::Clamp(EngagedEnemyCount, 1, 3);

	//Broadcast the value if needed
	if (MusicIntensity != Tempo)
	{
		MusicIntensity = Tempo;
		OnMusicTempoChangeDelegate.Broadcast(MusicIntensity);
	}
}*/

void AFireMage::AddToXP_Implementation(int32 InXP)
{
	AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState);
	MayhemPlayerState->AddToXP(InXP);
}

void AFireMage::AddToSpellXP_Implementation(int32 InSpellXP)
{
	AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState);
	MayhemPlayerState->AddToSpellXP(InSpellXP);
}

void AFireMage::LevelUp_Implementation()
{

}

int32 AFireMage::GetXP_Implementation() const
{
	const AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState);
	return MayhemPlayerState->GetXP();
}

int32 AFireMage::FindLevelForXP_Implementation(int32 InXP) const
{
	const AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState);
	return MayhemPlayerState->LevelUpInfo->FindLevelForXP(InXP);
}

int32 AFireMage::GetSpellPointsReward_Implementation(int32 Level) const
{
	const AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState);
	return MayhemPlayerState->LevelUpInfo->LevelUpInformation[Level].SpellPointAward;
}

void AFireMage::AddToPlayerLevel_Implementation(int32 InPlayerLevel)
{
	AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState);
	MayhemPlayerState->AddToLevel(InPlayerLevel);

	//Add any new abilities that are met by new level
	//TODO: This is now deprecated with how abilities are granted. UpdateAbilityStatuses should be removed fully
	/*if (UMayhemAbilitySystemComponent* MayhemASC = Cast<UMayhemAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		MayhemASC->UpdateAbilityStatuses(MayhemPlayerState->GetPlayerLevel());
	}*/
}

void AFireMage::AddToSpellPoints_Implementation(int32 InSpellPoints)
{
	AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState);
	MayhemPlayerState->AddToSpellPoints(InSpellPoints);
}

void AFireMage::ShowMagicCircle_Implementation(UMaterialInterface* DecalMaterial)
{
	if (AMayhemPlayerController* MayhemPlayerController = Cast<AMayhemPlayerController>(GetController()))
	{
		MayhemPlayerController->ShowMagicCircle(DecalMaterial);
	}
}

void AFireMage::HideMagicCircle_Implementation()
{
	if (AMayhemPlayerController* MayhemPlayerController = Cast<AMayhemPlayerController>(GetController()))
	{
		MayhemPlayerController->HideMagicCircle();
	}
}

FVector AFireMage::GetMagicCircleLocation_Implementation()
{
	if (AMayhemPlayerController* MayhemPlayerController = Cast<AMayhemPlayerController>(GetController()))
	{
		return MayhemPlayerController->GetMagicCircleLocation();
	}

	return FVector();
}

void AFireMage::SaveProgress_Implementation(const FName& CheckpointTag)
{
	AMayhemGameModeBase* MayhemGameMode = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(this));
	if (MayhemGameMode)
	{
		ULoadScreenSaveGame* SaveData = MayhemGameMode->RetrieveInGameSaveData();
		if (SaveData == nullptr) return;

		SaveData->PlayerStartTag = CheckpointTag;

		//Save player attributes
		if (AMayhemPlayerState* MayhemPlayerState = Cast<AMayhemPlayerState>(GetPlayerState()))
		{
			SaveData->PlayerLevel = MayhemPlayerState->GetPlayerLevel();
			SaveData->XP = MayhemPlayerState->GetXP();
			SaveData->SpellPoints = MayhemPlayerState->GetSpellPoints();
		}

		SaveData->MaxHealth = UMayhemAttributeSet::GetMaxHealthAttribute().GetNumericValue(GetAttributeSet());
		SaveData->MaxChaos = UMayhemAttributeSet::GetMaxChaosAttribute().GetNumericValue(GetAttributeSet());
		SaveData->Health = UMayhemAttributeSet::GetHealthAttribute().GetNumericValue(GetAttributeSet());
		SaveData->Chaos = UMayhemAttributeSet::GetChaosAttribute().GetNumericValue(GetAttributeSet());

		SaveData->bFirstTimeLoadIn = false;

		if (!HasAuthority()) return;

		UMayhemAbilitySystemComponent* MayhemASC = Cast<UMayhemAbilitySystemComponent>(AbilitySystemComponent);

		//Create the lambda delegate that will be executed for each ability
		FForEachAbility SaveAbilityDelegate;
		SaveData->SavedAbilities.Empty();
		SaveAbilityDelegate.BindLambda([this, MayhemASC, &SaveData](const FGameplayAbilitySpec& AbilitySpec)
			{
				const FGameplayTag AbilityTag = MayhemASC->GetAbilityTagFromSpec(AbilitySpec);
				UAbilityInfo* AbilityInfo = UMayhemAbilitySystemBPLibrary::GetAbilityInfo(this);
				FMayhemAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);

				FSavedAbility SavedAbility;
				SavedAbility.GameplayAbility = Info.Ability;
				SavedAbility.AbilityLevel = AbilitySpec.Level;
				SavedAbility.AbilitySlot = MayhemASC->GetInputTagFromAbilityTag(AbilityTag);
				SavedAbility.AbilityStatus = MayhemASC->GetStatusFromAbilityTag(AbilityTag);
				SavedAbility.AbilityTag = AbilityTag;
				SavedAbility.AbilityType = Info.AbilityType;

				SaveData->SavedAbilities.AddUnique(SavedAbility);
			});

		//Broadcast the delegate, causing the ability save data to be added to SaveData
		MayhemASC->ForEachAbility(SaveAbilityDelegate);

		MayhemGameMode->SaveInGameProgressData(SaveData);
	}
}

int32 AFireMage::GetPlayerLevel_Implementation()
{
	const AMayhemPlayerState* MayhemPlayerState = GetPlayerState<AMayhemPlayerState>();
	check(MayhemPlayerState);
	return MayhemPlayerState->GetPlayerLevel();
}

void AFireMage::Die(const FVector& DeathImpulse)
{
	Super::Die(DeathImpulse);

	OnPlayerDeathDelegate.Broadcast();
}
