// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MayhemPlayerController.generated.h"

class UDamageTextComponent;
class AMagicCircle;

/**
 *	AMayhemPlayerController
 * 
 *	This class serves as an extension of the base APlayerController class and will house Ability System logic for use with the player character
 * 
 *	Note: In the future will likely have to refactor enhanced input logic to remove it from player class (currently FireMage.cpp) and place it here
 */
UCLASS()
class MAYHEM_API AMayhemPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AMayhemPlayerController();
	void PlayerTick(float DeltaTime) override;
	UFUNCTION(Client, Reliable) //This should work for both server and client. Again, since this is SP, no impact is expected
	void ShowDamageNumber(float DamageAmount, ACharacter* TargetCharacter, bool bCriticalHit);

	UFUNCTION(BlueprintCallable)
	void ShowMagicCircle(UMaterialInterface* DecalMaterial = nullptr);
	UFUNCTION(BlueprintCallable)
	void HideMagicCircle();

	UFUNCTION(BlueprintCallable)
	FVector GetMagicCircleLocation();

protected:
	virtual void BeginPlay();

private:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDamageTextComponent> DamageTextComponentClass;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AMagicCircle> MagicCircleClass;

	UPROPERTY()
	TObjectPtr<AMagicCircle> MagicCircle;

	void UpdateMagicCircleLocation();
};
