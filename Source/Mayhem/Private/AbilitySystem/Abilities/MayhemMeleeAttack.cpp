// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MayhemMeleeAttack.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

void UMayhemMeleeAttack::HandleMeleeHit(AActor* OtherActor)
{
	//GEngine->AddOnScreenDebugMessage(3, 2.f, FColor::Magenta, FString("CALLED HANDLE MELEE HIT"));
	AActor* SourceAvatarActor = GetAvatarActorFromActorInfo();

	if (SourceAvatarActor == OtherActor) return;

	if (!UMayhemAbilitySystemBPLibrary::IsNotFriend(SourceAvatarActor, OtherActor)) return;

	FDamageEffectParams DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();

	//Apply the attached gameplay effect
	if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor))
	{
		//Set the death impulse information before passing to ApplyDamageEffect
		const FVector DeathImpulse = GetAvatarActorFromActorInfo()->GetActorForwardVector() * DamageEffectParams.DeathImpulseMagnitude;
		DamageEffectParams.DeathImpulse = DeathImpulse;

		//Set the knockback force IF a random roll allows for it
		const bool bKnockBack = FMath::RandRange(1, 100) < DamageEffectParams.KnockbackChance;
		if (bKnockBack)
		{
			//Change the rotation to point upwards 45 degrees and apply the knockback for MAGNITUDE
			FRotator Rotation = GetAvatarActorFromActorInfo()->GetActorRotation();
			Rotation.Pitch = 45.f;
			const FVector KnockbackDirection = Rotation.Vector();
			const FVector KnockbackForce = GetAvatarActorFromActorInfo()->GetActorForwardVector() * DamageEffectParams.KnockbackForceMagnitude;
			DamageEffectParams.KnockbackForce = KnockbackForce;
		}

		//Play sound component at hit actor location
		UGameplayStatics::PlaySoundAtLocation(this, FleshHit, OtherActor->GetActorLocation(), FRotator::ZeroRotator);
		
		DamageEffectParams.TargetAbilitySystemComponent = TargetASC;
		UMayhemAbilitySystemBPLibrary::ApplyDamageEffect(DamageEffectParams);
	}
}
