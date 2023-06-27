// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MayhemGameplayAbilityBase.h"
#include "MayhemProjectileSpell.generated.h"

class AMayhemProjectile;
class UGameplayEffect;

/**
 *	UMayhemProjectileSpell
 * 
 *	This class serves as the intermediary between AMayhemProjectile and UMayhemGameplayAbilityBase. It creates a projectile object that has GAS functionality within
 *	
 *	Main features:
 *		- Inherits both projectile and GAS functionality to create a projectile based ability
 * 
 */
UCLASS()
class MAYHEM_API UMayhemProjectileSpell : public UMayhemGameplayAbilityBase
{
	GENERATED_BODY()
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	UFUNCTION(BlueprintCallable, Category = "Projectile")
	void SpawnProjectile(); //This function is going to be used in BP so that the activate ability function is only called after waiting for a specific anim notify

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<AMayhemProjectile> ProjectileClass;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass;

private:
	void TraceToScreenCenter(FRotator& Rotation, const FVector& SocketLocation);


};
