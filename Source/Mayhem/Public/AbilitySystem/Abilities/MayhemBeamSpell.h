// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MayhemDamageGameplayAbility.h"
#include "MayhemBeamSpell.generated.h"

/**
 *	UMayhemBeamSpell
 * 
 *	This class contains the necessary logic to project a beam type spell from player.
 */
UCLASS()
class MAYHEM_API UMayhemBeamSpell : public UMayhemDamageGameplayAbility
{
	GENERATED_BODY()

public:


protected:
	//UFUNCTION(BlueprintCallable, Category = "Beam")
	//void MultiLineXYTrace(const FVector& CenterLocation, const FVector& ForwardVector, int32 NumPoints = 6, float DistanceFromCenter = 50.f);

	UFUNCTION(BlueprintCallable, Category = "Beam")
	void MultiLineBeamTrace(const FVector& CenterLocation, const FVector& ForwardVector, TArray<AActor*>& OutHitActors, int32 NumXYPoints = 4, int32 NumZPoints = 4, float DistanceFromCenter = 15.f);

	UFUNCTION(BlueprintCallable, Category = "Beam")
	void MultiBoxBeamTrace(TArray<AActor*>& OutHitActors, FVector BoxExtent = FVector(12.f, 12.f, 12.f));

	//May not need capsule radius / half height. Clean up later
	UPROPERTY(EditAnywhere)
	float CapsuleRadius = 50.f;

	UPROPERTY(EditAnywhere)
	float CapsuleHalfHeight = 100.f;
	
};
