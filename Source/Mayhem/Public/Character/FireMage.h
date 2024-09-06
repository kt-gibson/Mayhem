// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "GameplayTagContainer.h" //Used for input tags
#include "Interaction/PlayerInterface.h"
#include "FireMage.generated.h"

class UCameraComponent;
class UInputMappingContext;
class UInputComponent;
class UInputAction;
class UMayhemInputConfig;
class UMayhemAbilitySystemComponent;
class UMetaSoundSource;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMusicTempoChange, int32, Tempo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDeathSignature);

/*
*	AFireMage
*
*	This class derives from base character and serves as the player character. Note: The name should be changed to something more generic but that can be done later in a refactor.
*
*	Main features:
*
*		- Interfaces with gameplay ability system (GAS) inherited from ABaseCharacter
*		- Implements enhanced input for movement logic (Run, Jump, Fire)
*		- Implements ability input actions that are bound via delegate in MayhemInputComponent
*		
*/

USTRUCT(BlueprintType)
struct FMusicInputParams
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UMetaSoundSource> MetaSoundSong;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SongLength;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SongReverbTail;

};

UCLASS()
class MAYHEM_API AFireMage : public ABaseCharacter, public IPlayerInterface
{
	GENERATED_BODY()
	
public:
	AFireMage();
	virtual void Tick(float DeltaTime) override;
	virtual void PossessedBy(AController* NewController) override; // This is used for ability system replication. Since a player state is being used need to initialize GAS when pawn is possessed. This sets server side
	virtual void OnRep_PlayerState() override; //Similar to possessedby but is for client
	virtual void Jump() override;
	//void IncrementEngageCount(int32 Amount);

	//Player interface
	virtual void AddToXP_Implementation(int32 InXP) override;
	virtual void AddToSpellXP_Implementation(int32 InSpellXP) override;
	virtual void LevelUp_Implementation() override;
	virtual int32 GetXP_Implementation() const override;
	virtual int32 FindLevelForXP_Implementation(int32 InXP) const override;
	virtual int32 GetSpellPointsReward_Implementation(int32 Level) const override;
	virtual void AddToPlayerLevel_Implementation(int32 InPlayerLevel) override;
	virtual void AddToSpellPoints_Implementation(int32 InSpellPoints) override;
	virtual void ShowMagicCircle_Implementation(UMaterialInterface* DecalMaterial) override;
	virtual void HideMagicCircle_Implementation() override;
	virtual FVector GetMagicCircleLocation_Implementation() override;
	virtual void SaveProgress_Implementation(const FName& CheckpointTag) override;

	//Combat interface
	virtual int32 GetPlayerLevel_Implementation() override;
	virtual void Die(const FVector& DeathImpulse) override;

	UPROPERTY(BlueprintAssignable)
	FMusicTempoChange OnMusicTempoChangeDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnPlayerDeathSignature OnPlayerDeathDelegate;

protected:
	virtual void BeginPlay() override;

	//Input Functions
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	void Move(const FInputActionValue& InputActionValue);
	void Look(const FInputActionValue& InputActionValue);

	void LoadProgress();

	//Input Variables
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> MageContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MovementAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	//Audio
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	TArray<FMusicInputParams> MusicParams;

private:
	//Functions
	virtual void InitAbilityActorInfo() override;
	//Adding ability inputs to player class. May need to move to player controller
	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);
	void AbilityInputTagHeld(FGameplayTag InputTag);

	//Variables
	//Camera Variables
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	//Adding ability inputs to player class. May need to move to player controller
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UMayhemInputConfig> InputConfig;

	UPROPERTY()
	TObjectPtr<UMayhemAbilitySystemComponent> MayhemAbilitySystemComponent;

	UMayhemAbilitySystemComponent* GetASC();

	//Music
	int32 EngagedEnemyCount = 0;
	int32 MusicIntensity = 1;

};
