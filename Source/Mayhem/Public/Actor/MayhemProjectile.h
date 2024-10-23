// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
//#include "GameplayEffectTypes.h" //Needed for FGameplayEffectSpecHandle
#include "MayhemAbilityTypes.h"
#include "MayhemProjectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UParticleSystem;
class UParticleSystemComponent;
class UNiagaraSystem;
class UNiagaraComponent;
//class USoundBase;

/*
*	AMayhemProjectile
* 
*	This class serves as a base projectile class that other classes can derive from or implement by TSubClassOf
* 
*	Main features:
*		- Implements basic projectile logic such as collision (sphere overlap), lifetime, object destruction, etc
* 
*/

UCLASS()
class MAYHEM_API AMayhemProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	AMayhemProjectile();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(BlueprintReadWrite, meta = (ExposeOnSpawn = true))
	FDamageEffectParams DamageEffectParams;

	UPROPERTY()
	TObjectPtr<USceneComponent> HomingTargetSceneComponent;

	TObjectPtr<UNiagaraComponent> ProjectileEffectComponent;

protected:
	virtual void BeginPlay() override;
	virtual void Destroyed() override;
	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable)
	virtual void OnHit();

	TObjectPtr<UAudioComponent> TrailingSoundComponent;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Sphere; //Making the assumption that all projectiles will use sphere for collision. If this changes make the class more generic so blueprints can be used to set features

	//TODO: Add particle/niagara effects and sounds
	//UPROPERTY(EditAnywhere)
	//TObjectPtr<UParticleSystem> TracerParticles;
	//UPROPERTY(EditAnywhere)
	//TObjectPtr<UParticleSystem> ImpactParticles;
	//TObjectPtr<UParticleSystemComponent> TracerParticleSystem;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> ImpactEffect;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> ProjectileEffect;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> ImpactSound;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> TrailingSound;

	float LifeSpan = 10.f;
	bool bHit = false; //Using this for the edge case that destroy replciates before sphere overlap does to clients. Will only be an issue if MP becomes in scope but getting ahead of that now

};
