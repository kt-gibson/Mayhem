// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/MayhemProjectile.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Mayhem/Mayhem.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Components/AudioComponent.h"
#include "NiagaraFunctionLibrary.h"

AMayhemProjectile::AMayhemProjectile()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	SetRootComponent(Sphere);
	Sphere->SetCollisionObjectType(ECC_Projectile);
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	Sphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	Sphere->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Overlap);
	Sphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
	ProjectileMovement->InitialSpeed = 550.f;
	ProjectileMovement->MaxSpeed = 550.f;
	ProjectileMovement->ProjectileGravityScale = 0.f;
}

void AMayhemProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	//Spawn particle system and attach to collision sphere
	/*if (TracerParticles)
	{
		TracerParticleSystem = UGameplayStatics::SpawnEmitterAttached(
			TracerParticles,
			Sphere,
			FName(),
			GetActorLocation(),
			GetActorRotation(),
			EAttachLocation::KeepWorldPosition
		);
	}*/

	if (ProjectileEffect)
	{
		ProjectileEffectComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(
			ProjectileEffect,
			Sphere,
			FName(),
			GetActorLocation(),
			GetActorRotation(),
			//GetActorForwardVector().Rotation(),
			EAttachLocation::KeepWorldPosition,
			true
		);
	}

	SetLifeSpan(LifeSpan);

	TrailingSoundComponent = UGameplayStatics::SpawnSoundAttached(TrailingSound, GetRootComponent());

	Sphere->OnComponentBeginOverlap.AddDynamic(this, &AMayhemProjectile::OnSphereOverlap);
}

void AMayhemProjectile::OnHit()
{
	UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation(), FRotator::ZeroRotator);
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, GetActorLocation());
	if (TrailingSoundComponent)
	{
		TrailingSoundComponent->Stop();
		TrailingSoundComponent->DestroyComponent();
	}
	bHit = true;
}

//This function is primarily called for the edge case that Destroy might replicate before overlap does to clients. It's MP specific so unlikely to happen in SP
void AMayhemProjectile::Destroyed()
{
	//IsValid is not sufficient to catch 100% of instances where this actor might be garbage collected even if it passes
	//nullptr check. Adding in IsValidLowLevelFast to help reduce / eliminate the occasionall nullptr errors
	if (IsValid(TrailingSoundComponent) && TrailingSoundComponent->IsValidLowLevelFast())
	{
		TrailingSoundComponent->Stop();
		TrailingSoundComponent->DestroyComponent();
	}

	if (!bHit && !HasAuthority()) OnHit();

	Super::Destroyed();
}

//This function detects a sphereoverlap with an enemy and calls the BP Library function ApplyDamageEffect to apply the relevant damage attributes to the actor
//Refactor Oct 25, 2023 - Changed this function to use DamageEffectParams instead of dealing with a DamageEffectSpecHandle
void AMayhemProjectile::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation(), FRotator::ZeroRotator);
	//UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, GetActorLocation());
	//LoopingSoundComponent->Stop();
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("INSIDE SPHERE OVERLAP - CHECKING COLLISION"));
	//GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("MontageTag: %s"), *OtherActor->GetName()));
	AActor* SourceAvatarActor = DamageEffectParams.SourceAbilitySystemComponent->GetAvatarActor();

	//Temporary nullptr fix when enemy is destroyed - just destroy this actor and do nothing. Look into later still apply damage if possible
	if (SourceAvatarActor == nullptr)
	{
		Destroy();
		return;
	}

	//if (DamageEffectSpecHandle.Data.IsValid() && DamageEffectSpecHandle.Data.Get()->GetContext().GetEffectCauser() == OtherActor) return;
	if (SourceAvatarActor == OtherActor) return;

	//if (!UMayhemAbilitySystemBPLibrary::IsNotFriend(DamageEffectSpecHandle.Data.Get()->GetContext().GetEffectCauser(), OtherActor)) return;
	if (!UMayhemAbilitySystemBPLibrary::IsNotFriend(SourceAvatarActor, OtherActor)) return;
	
	if (HasAuthority() /* && OtherActor && !OtherActor->ActorHasTag(TEXT("Player"))*/) //This gets around spawning the projectile and it immediately colliding with player
	{
		//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("INSIDE DESTROY BLOCK"));
		//Play hit particles at impact location
		UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation(), FRotator::ZeroRotator);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, GetActorLocation());

		//Apply the attached gameplay effect
		if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor))
		{
			//Set the death impulse information before passing to ApplyDamageEffect
			const FVector DeathImpulse = GetActorForwardVector() * DamageEffectParams.DeathImpulseMagnitude;
			DamageEffectParams.DeathImpulse = DeathImpulse;

			//Set the knockback force IF a random roll allows for it
			const bool bKnockBack = FMath::RandRange(1, 100) < DamageEffectParams.KnockbackChance;
			if (bKnockBack)
			{
				//Change the rotation to point upwards 45 degrees and apply the knockback for MAGNITUDE
				FRotator Rotation = GetActorRotation();
				Rotation.Pitch = 45.f;
				const FVector KnockbackDirection = Rotation.Vector();
				const FVector KnockbackForce = GetActorForwardVector() * DamageEffectParams.KnockbackForceMagnitude;
				DamageEffectParams.KnockbackForce = KnockbackForce;
			}

			//Working - This is meant to check if the hit result is a shield component. If so need to set some data on blocking.
			//UStaticMeshComponent* StaticMesh = Cast<UStaticMeshComponent>(SweepResult.GetComponent());
			//SweepResult.Component->ComponentHasTag(FName("Shield"))
			//Assuming that getting the tag will be enough. This avoids casting.
			if (SweepResult.Component->ComponentHasTag(FName("Shield")))
			{
				DamageEffectParams.bIsBlockedhit = true;
			}

			//TargetASC->ApplyGameplayEffectSpecToSelf(*DamageEffectSpecHandle.Data.Get()); //Other Actor applies the effect to themself
			DamageEffectParams.TargetAbilitySystemComponent = TargetASC;
			
			//Certain projectiles will have radial damage applied. However, we need to apply hit damage first. This means set bIsRadialDamage
			//to false, process the hit, then reset it back to true and do the area of effect logic
			const bool bIsRadialDamage = DamageEffectParams.bIsRadialDamage;
			DamageEffectParams.bIsRadialDamage = false;

			UMayhemAbilitySystemBPLibrary::ApplyDamageEffect(DamageEffectParams);

			//Fireball and similar abilities - if this projectile is flagged as having radial damage, process it
			//NOTE: Since this is done inside of an attempt to get target ASC, this will not do radial damage if we hit a static mesh
			if (bIsRadialDamage)
			{
				DamageEffectParams.bIsRadialDamage = true;
				TArray<AActor*> HitActors;
				const TArray<AActor*> IgnoreActors = { SourceAvatarActor }; //Consider ignoring hit actor but leaving for now
				UMayhemAbilitySystemBPLibrary::GetLivePlayersWithinRadius(this, HitActors, IgnoreActors, DamageEffectParams.RadialDamageOuterRadius, GetActorLocation());

				for (AActor* HitActor : HitActors)
				{
					if (UAbilitySystemComponent* HitActorASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor))
					{
						DamageEffectParams.TargetAbilitySystemComponent = HitActorASC;
						UMayhemAbilitySystemBPLibrary::ApplyDamageEffect(DamageEffectParams);
					}
				}
			}
		}
		//If we failed to do the ASC cast still try to get live actors in radius (only do this if we have radial damage)
		else if (DamageEffectParams.bIsRadialDamage)
		{
			TArray<AActor*> HitActors;
			const TArray<AActor*> IgnoreActors = { SourceAvatarActor }; //Consider ignoring hit actor but leaving for now
			UMayhemAbilitySystemBPLibrary::GetLivePlayersWithinRadius(this, HitActors, IgnoreActors, DamageEffectParams.RadialDamageOuterRadius, GetActorLocation());

			for (AActor* HitActor : HitActors)
			{
				if (UAbilitySystemComponent* HitActorASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor))
				{
					DamageEffectParams.TargetAbilitySystemComponent = HitActorASC;
					UMayhemAbilitySystemBPLibrary::ApplyDamageEffect(DamageEffectParams);
				}
			}
		}
		
		Destroy(); //Note: Currently my sphere's are overlapping with character. Need to implement an owner check
	}
	else
	{
		bHit = true; //This is used by Destroyed when replicating to clients so that necessary effects get played regardless of what replicates first
	}
}

