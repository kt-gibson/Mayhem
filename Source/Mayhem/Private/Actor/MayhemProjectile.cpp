// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/MayhemProjectile.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Mayhem/Mayhem.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"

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
	if (TracerParticles)
	{
		TracerParticleSystem = UGameplayStatics::SpawnEmitterAttached(
			TracerParticles,
			Sphere,
			FName(),
			GetActorLocation(),
			GetActorRotation(),
			EAttachLocation::KeepWorldPosition
		);
	}

	SetLifeSpan(LifeSpan);
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &AMayhemProjectile::OnSphereOverlap);
}

//This function is primarily called for the edge case that Destroy might replicate before overlap does to clients. It's MP specific so unlikely to happen in SP
void AMayhemProjectile::Destroyed()
{
	if (!bHit && !HasAuthority())
	{
		//TODO: Play sound and particles at location. If looping sound, stop it.
		//UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation(), FRotator::ZeroRotator);
		//UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, GetActorLocation());
		//LoopingSoundComponent->Stop();
		if (ImpactParticles)
		{
			UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactParticles, GetActorTransform());
		}
	}
	Super::Destroyed();
}

void AMayhemProjectile::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation(), FRotator::ZeroRotator);
	//UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, GetActorLocation());
	//LoopingSoundComponent->Stop();
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("INSIDE SPHERE OVERLAP - CHECKING COLLISION"));
	//GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("MontageTag: %s"), *OtherActor->GetName()));
	if (DamageEffectSpecHandle.Data.IsValid() && DamageEffectSpecHandle.Data.Get()->GetContext().GetEffectCauser() == OtherActor) return;

	if (!UMayhemAbilitySystemBPLibrary::IsNotFriend(DamageEffectSpecHandle.Data.Get()->GetContext().GetEffectCauser(), OtherActor)) return;
	
	if (HasAuthority() /* && OtherActor && !OtherActor->ActorHasTag(TEXT("Player"))*/) //This gets around spawning the projectile and it immediately colliding with player
	{
		//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("INSIDE DESTROY BLOCK"));
		//Play hit particles at impact location
		if (ImpactParticles)
		{
			UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactParticles, GetActorTransform());
		}
		//Apply the attached gameplay effect
		if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor))
		{
			TargetASC->ApplyGameplayEffectSpecToSelf(*DamageEffectSpecHandle.Data.Get()); //Other Actor applies the effect to themself
		}
		
		Destroy(); //Note: Currently my sphere's are overlapping with character. Need to implement an owner check
	}
	else
	{
		bHit = true; //This is used by Destroyed when replicating to clients so that necessary effects get played regardless of what replicates first
	}
}


