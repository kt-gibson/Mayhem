// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "EnemyInterface.generated.h"

//class AFireMage;

UENUM(BlueprintType)
enum class ESpeed : uint8
{
	Idle,
	Walk,
	Run
};

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UEnemyInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class MAYHEM_API IEnemyInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void SetCombatTarget(AActor* InCombatTarget);
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	AActor* GetCombatTarget() const;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void SetMovementSpeed(ESpeed Speed);
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void GetIdealRange(float& AttackRadius, float& DefendRadius);
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void SetPointOfInterest(FVector InPointOfInterest);
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	FVector GetPointOfInterest() const;

};
