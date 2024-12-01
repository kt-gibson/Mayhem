// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MayhemProjectileSpell.h"
#include "Actor/MayhemProjectile.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Mayhem/Public/MayhemGameplayTags.h"
//#include "NiagaraComponent.h"

void UMayhemProjectileSpell::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);


}

//This function will spawn a projectile and angle it towards the center screen using a ray trace. It is blueprint callable for use with anim notifies
void UMayhemProjectileSpell::SpawnProjectile(const FGameplayTag& SocketTag, bool bIsPlayer, const FVector& TargetLocation, bool bRandomizeTarget)//Refactor - Include param for whether player is spawning, also either need socket location or socket tag, Need a combat target too for AI
{
	//const bool bIsServer = HasAuthority(&ActivationInfo); //This will be true in SP - Since I migrated the below code from Acivate Ability need a new way to get authority info
	const bool bIsServer = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!bIsServer) return;

	//Note - currently hard coding right hand attacks since this is used by player. This will need to change once ranged enemies are being created
	const FVector SocketLocation = ICombatInterface::Execute_GetCombatSocketLocation(
		GetAvatarActorFromActorInfo(),
		//FMayhemGameplayTags::Get().CombatSocket_RightHand
		SocketTag); //Need to use Execute_ because this is BlueprintNativeEvent //GetAvatarActorFromActorInfo taken from GAS

	FRotator Rotation;
	if (bIsPlayer)
		TraceToScreenCenter(Rotation, SocketLocation); //This function will project a trace to some point x units from center screen and get a vector between socket location and target.
	else
	{
		if (bRandomizeTarget)
		{
			const float RandY = FMath::RandRange(-300.f, 300.f); //3 Meters left and right of target
			FVector RandomizedTargetLocation = FVector(TargetLocation.X, TargetLocation.Y + RandY, TargetLocation.Z);
			Rotation = (RandomizedTargetLocation - SocketLocation).Rotation();
		}
		else
			Rotation = (TargetLocation - SocketLocation).Rotation();
	}

	//Test block for fixing rotation on projectile
	//Rotation = GetAvatarActorFromActorInfo()->GetActorForwardVector().Rotation();

	FTransform SpawnTransform;
	SpawnTransform.SetLocation(SocketLocation);
	SpawnTransform.SetRotation(Rotation.Quaternion()); //Set the spawn transform rotation

	AMayhemProjectile* Projectile = GetWorld()->SpawnActorDeferred<AMayhemProjectile>(ProjectileClass,
		SpawnTransform,
		GetOwningActorFromActorInfo(),
		Cast<APawn>(GetOwningActorFromActorInfo()),
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn); //Spawn deferred is super useful when needing to apply attributes (eg. gameplay effects) before actually spawning the actor

	//Old code for applying spec damage
	//Give projectile a gameplay effect spec for causing damage
	//const UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo()); //Get the ASC from the actor
	//const FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), SourceASC->MakeEffectContext()); //Generate the spec handle (lightweight version of Gameplay Effect)

	//const FMayhemGameplayTags GameplayTags = FMayhemGameplayTags::Get();

	//Loop through damage types
	/*for (auto& Pair : DamageTypes)
	{
		const float ScaledDamage = Pair.Value.GetValueAtLevel(GetAbilityLevel());
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, Pair.Key, ScaledDamage); //Assign the gameplay tag and damage to the spec handle
	}*/

	//Refactored damage to no longer be a TMap. Will just use individual variables now
	//const float ScaledDamage = Damage.GetValueAtLevel(GetAbilityLevel());
	//UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamageType, ScaledDamage); //Assign the gameplay tag and damage to the spec handle

	//Projectile->DamageEffectSpecHandle = SpecHandle; //Assign the handle that the projectile will contain

	//Oct 25 2023 - New code for apply spec damage
	Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults(); //Defaulting null since we don't know the target actor yet (should be handled in overlap)

	Projectile->FinishSpawning(SpawnTransform);

	//Test block for updating niagara rotation
	//FVector ProjectileVeloctity = Projectile->GetVelocity().GetSafeNormal();
	//FRotator TrailRotation = ProjectileVeloctity.Rotation();
	//Projectile->ProjectileEffectComponent->SetWorldRotation(TrailRotation);
}

/*	This function will send a ray trace to center screen and create a vector between socket location and screen center.This will get the rotation needed for spawning a projectile.
*	It serves as a helper function to SpawnProjectile
* 
*	Inputs:
*	Rotation - This is a variable passed by reference that will be set inside this function
*	SocketLocation - This const reference is the socket location already derived by caller
*/
void UMayhemProjectileSpell::TraceToScreenCenter(FRotator& Rotation, const FVector& SocketLocation)
{
	//1. Get the trace from screen center to some point
	//Going to trace to center of screen so need viewport size
	FVector2D ViewportSize;
	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->GetViewportSize(ViewportSize);
	}

	FVector2D CrosshairLocation(ViewportSize.X / 2.f, ViewportSize.Y / 2.f); //Divide each by two to get center
	//Convert from screen space to world space
	FVector CrosshairWorldPosition;
	FVector CrosshairWorldDirection;
	bool bScreenToWorld = UGameplayStatics::DeprojectScreenToWorld(
		UGameplayStatics::GetPlayerController(this, 0), //Each player is 0 on their own machine
		CrosshairLocation,
		CrosshairWorldPosition,
		CrosshairWorldDirection
	);

	if (bScreenToWorld)
	{
		//Do the line trace
		FVector Start = CrosshairWorldPosition;

		//Going to assume that if we're in this function then casting to icombatinterface has a valid actor. NOTE: If I use abilities for enemies it might cause problems!
		float DistanceToCharacter = (GetAvatarActorFromActorInfo()->GetActorLocation() - Start).Size();
		Start += CrosshairWorldDirection * (DistanceToCharacter + 100.f); //Move start position in front of character to avoid self collisions
		FVector Target = Start + CrosshairWorldDirection * 5000.f; //Multiply by some arbitrary value for testing purposes. This scales vector beyond unit length

		//2. Using the socket location get the vector/rotation from 
		//Now that I have some end point get the socket location and basically draw a vector from socket -> end. This should get the rotation needed
		Rotation = (Target - SocketLocation).Rotation();
	}
}
