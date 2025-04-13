// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/Data/CharacterClassInfo.h"
#include "CombatInterface.generated.h"

class UAnimMontage;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnDamageSignature, float /*DamageAmount*/);

USTRUCT(BlueprintType)
struct FTaggedMontage
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UAnimMontage* Montage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag MontageTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag SocketTag;
};

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType)
class UCombatInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 *	ICombatInterface
 * 
 *	This class is currently used for combat related items. It's primary purpose is to retrieve combat related info - eg. Combat socket locations
 * 
 */
class MAYHEM_API ICombatInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	FVector GetCombatSocketLocation(const FGameplayTag& SocketTag); //Note - going to have two combat sockets so might do this in two functions or as an array

	virtual void Die(const FVector& DeathImpulse) = 0; //This notation indicates that a function MUST be implemented by any classes inheriting from ICombatInterface

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool IsDead() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	AActor* GetAvatar();

	UFUNCTION(BlueprintNativeEvent)
	int32 GetPlayerLevel();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void UpdateFacingTarget(const FVector& Target);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable) //Means we don't have to mark this function as virtual - it's done my the compiler. Also exposes to blueprint
	UAnimMontage* GetHitReactMontage(); //This is overridden in base character

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	TArray<FTaggedMontage> GetAttackMontages();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	FTaggedMontage GetTaggedMontageByTag(const FGameplayTag& MontageTag);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	int32 GetMinionCount();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void IncrementMinionCount(int32 Amount);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	ECharacterClass GetCharacterClass();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetInBeamLoop(bool bInLoop);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetInSwirlLoop(bool bInLoop);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetUseTwoHandAnimation(bool bUseTwoHandAnim);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SetIsBlocking(bool bInIsBlocking);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool GetIsBlocking();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SetHomingSceneComponent(USceneComponent* SceneComponent);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	USceneComponent* GetHomingSceneComponent() const;

	virtual FOnDamageSignature& GetOnDamageSignature() = 0;
};
