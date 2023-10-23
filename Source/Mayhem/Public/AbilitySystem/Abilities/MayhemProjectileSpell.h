// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MayhemDamageGameplayAbility.h"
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
class MAYHEM_API UMayhemProjectileSpell : public UMayhemDamageGameplayAbility
{
	GENERATED_BODY()
	
public:
	virtual FString GetDescription(int32 Level) override;
	virtual FString GetNextLevelDescription(int32 Level) override;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	//Refactor notes: Currently passing in a bool for IsPlayer and a target location that isn't used by player calls to this function. Since BP functions can't be overloaded chose this implementation
	UFUNCTION(BlueprintCallable, Category = "Projectile")
	void SpawnProjectile(const FGameplayTag& SocketTag, bool bIsPlayer, const FVector& TargetLocation); //This function is going to be used in BP so that the activate ability function is only called after waiting for a specific anim notify

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<AMayhemProjectile> ProjectileClass;

private:
	void TraceToScreenCenter(FRotator& Rotation, const FVector& SocketLocation);


};
