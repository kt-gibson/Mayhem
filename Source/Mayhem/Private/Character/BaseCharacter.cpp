// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BaseCharacter.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "Mayhem/Mayhem.h"
#include "Components/CapsuleComponent.h"
#include "Mayhem/Public/MayhemGameplayTags.h"
#include "Components/BoxComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Game/MayhemGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystem/Data/RealmEffectData.h"
#include "Mayhem/MayhemGameModeBase.h"
//#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
//#include "AbilitySystem/Abilities/MayhemDamageGameplayAbility.h"
//#include "AbilitySystemBlueprintLibrary.h"

ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	GetMesh()->SetCollisionResponseToChannel(ECC_Projectile, ECR_Overlap);
	//GetMesh()->SetGenerateOverlapEvents(true); //Enable later if doing this in BP is unwieldy

	Weapon = CreateDefaultSubobject<UStaticMeshComponent>("Weapon");
	Weapon->SetupAttachment(GetMesh(), FName("WeaponHandSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Shield = CreateDefaultSubobject<UStaticMeshComponent>("Shield");
	Shield->SetupAttachment(GetMesh(), FName("ShieldSocket"));
	Shield->SetCollisionResponseToChannel(ECC_Projectile, ECR_Overlap);

	WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Weapon Box"));
	WeaponBox->SetupAttachment(Weapon);
	//Set collision settings
	WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	WeaponBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);

	HomingSceneComponent = GetRootComponent();
}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAnimMontage* ABaseCharacter::GetHitReactMontage_Implementation()
{
	return HitReactMontage;
}

TArray<FTaggedMontage> ABaseCharacter::GetAttackMontages_Implementation()
{
	return AttackMontages;
}

FTaggedMontage ABaseCharacter::GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag)
{
	for (FTaggedMontage TaggedMontage : AttackMontages)
	{
		if (TaggedMontage.MontageTag == MontageTag)
		{
			return TaggedMontage;
		}
	}

	return FTaggedMontage();
}

int32 ABaseCharacter::GetMinionCount_Implementation()
{
	return MinionCount;
}

void ABaseCharacter::IncrementMinionCount_Implementation(int32 Amount)
{
	MinionCount += Amount;
}

ECharacterClass ABaseCharacter::GetCharacterClass_Implementation()
{
	return CharacterClass;
}

FOnDamageSignature& ABaseCharacter::GetOnDamageSignature()
{
	return OnDamageDelegate;
}

//Note - if used by character may need to make this an overridable function
void ABaseCharacter::SetIsBlocking_Implementation(bool bInIsBlocking)
{
	//GEngine->AddOnScreenDebugMessage(1, 8.f, FColor::Green, FString::Printf(TEXT("Setting collision to: %s"), bInIsBlocking));
	bIsBlocking = bInIsBlocking;
	//Change movement speed based on blocking status
	GetCharacterMovement()->MaxWalkSpeed = bIsBlocking ? BlockMovementSpeed : MaxMovementSpeed;
}

//Note - if used by character may need to make this an overridable function
bool ABaseCharacter::GetIsBlocking_Implementation()
{
	return bIsBlocking;
}

void ABaseCharacter::SetHomingSceneComponent_Implementation(USceneComponent* SceneComponent)
{
	HomingSceneComponent = SceneComponent;
}

USceneComponent* ABaseCharacter::GetHomingSceneComponent_Implementation() const
{
	return HomingSceneComponent;
}

void ABaseCharacter::SetWeaponCollision(ECollisionEnabled::Type CollisionEnabled)
{
	if (Weapon)
	{
		GEngine->AddOnScreenDebugMessage(1, 8.f, FColor::Green, FString::Printf(TEXT("Setting collision to: %d"), CollisionEnabled));
		WeaponBox->SetCollisionEnabled(CollisionEnabled);
		//WeaponBox->SetCollisionResponseToChannel(ECC_Pawn, )
	}
}

void ABaseCharacter::Die(const FVector& DeathImpulse)
{
	//Note: If a weapon is attached - detach it here using Weapon->DetachFromComponent(EDetachmentRule::KeepWorld, true);
	MulticastHandleDeath(DeathImpulse);
}

float ABaseCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float DamageTaken = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	OnDamageDelegate.Broadcast(DamageTaken);
	return DamageTaken;
}

//Building this for replication but as this is SP won't actually matter. This will use ragdolling instead of animations - consider adding animations later if needed
//Note: Could be super fun to have ragdolls that go flying when player really blasts foes (could have magnitude set by amount damage went past zero)
void ABaseCharacter::MulticastHandleDeath_Implementation(const FVector& DeathImpulse) //Multicast functions need _Implementation
{
	//Detach Weapon - curious if I need a nullptr check
	Weapon->SetSimulatePhysics(true);
	Weapon->SetEnableGravity(true);
	Weapon->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	Weapon->AddImpulse(DeathImpulse * 0.1f, NAME_None, true);
	SetWeaponCollision(ECollisionEnabled::NoCollision);

	Shield->SetSimulatePhysics(true);
	Shield->SetEnableGravity(true);
	Shield->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	Shield->AddImpulse(DeathImpulse * 0.1f, NAME_None, true);

	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	GetMesh()->AddImpulse(DeathImpulse, NAME_None, true); //The true tells this function to ignore mass
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Dissolve();
	bDead = true;
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	//Bind the weapon box overlap event - this will only be called if anim montage sends the relevant event to enable collision
	//WeaponBox->OnComponentBeginOverlap.AddDynamic(this, &ABaseCharacter::OnBoxOverlap);
}

FVector ABaseCharacter::GetCombatSocketLocation_Implementation(const FGameplayTag& SocketTag)
{
	//GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("MontageTag: %s"), *MontageTag.GetTagName().ToString()));
	const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get();
	//return GetMesh()->GetSocketLocation(RightHandSocketName);
	/*if (MontageTag.MatchesTagExact(FMayhemGameplayTags::Get().Montage_Attack_Weapon) && IsValid(Weapon))
	{
		return GetMesh()->GetSocketLocation(WeaponSocketName); //Currently only using right hand for spawning projectiles. This is for testing
	}*/
	if (SocketTag.MatchesTagExact(FMayhemGameplayTags::Get().CombatSocket_LeftHand))
	{
		return GetMesh()->GetSocketLocation(LeftHandSocketName); //Currently only using right hand for spawning projectiles. This is for testing
	}
	if (SocketTag.MatchesTagExact(FMayhemGameplayTags::Get().CombatSocket_RightHand))
	{
		return GetMesh()->GetSocketLocation(RightHandSocketName); //Currently only using right hand for spawning projectiles. This is for testing
	}

	return FVector();
}

bool ABaseCharacter::IsDead_Implementation() const
{
	return bDead;
}

AActor* ABaseCharacter::GetAvatar_Implementation()
{
	return this;
}

void ABaseCharacter::InitAbilityActorInfo()
{

}

//The purpose of this function is to initialize any core attributes for a given character. This can be player or enemy
void ABaseCharacter::InitializeCoreAttributes() const
{
	check(IsValid(GetAbilitySystemComponent()));
	check(DefaultCoreAttributes);
	//Create gameplay effect spec and pass to apply function
	const FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext(); //Make a context handle
	const FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(DefaultCoreAttributes, 1.f, ContextHandle); //Make the spec to go in the context
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), GetAbilitySystemComponent()); //Pass the handle into apply spec to target
}

//The purpose of this function is to add any starting abilities to a given character. This is defined in BP
void ABaseCharacter::AddCharacterAbilities()
{
	UMayhemAbilitySystemComponent* MayhemASC = CastChecked<UMayhemAbilitySystemComponent>(AbilitySystemComponent);
	if (!HasAuthority()) return;

	MayhemASC->AddCharacterAbilities(StartupAbilities);
	MayhemASC->AddCharacterPassiveAbilities(StartupPassiveAbilities);
}

void ABaseCharacter::Dissolve()
{
	if (IsValid(DissolveMaterialInstance))
	{
		UMaterialInstanceDynamic* DynamicMatInst = UMaterialInstanceDynamic::Create(DissolveMaterialInstance, this);
		GetMesh()->SetMaterial(0, DynamicMatInst); //Note: If multiple materials used then need to do this for each item
		StartDissolveTimeline(DynamicMatInst);
	}
}

//This function uses the gameplay instance (later to be loaded from save for play session persistance) to see what GEs need to be applied.
//Currently this is only used by enemy but will later apply to player
void ABaseCharacter::ApplyRealmEffects() const
{
	check(IsValid(GetAbilitySystemComponent()));

	if (UMayhemGameInstance* MayhemGI = Cast<UMayhemGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		if (AMayhemGameModeBase* MayhemGameMode = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(this)))
		{
			TArray<FGameplayTag> RealmEffectTags = MayhemGI->GetRealmEffectTags();

			for (int32 i = 0; i < RealmEffectTags.Num(); i++)
			{
				TSubclassOf<UGameplayEffect> RealmGE = MayhemGameMode->RealmEffectData->GetRealmGameplayEffectFromTag(RealmEffectTags[i]);

				check(RealmGE);
				//Create gameplay effect spec and pass to apply function
				const FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext(); //Make a context handle
				const FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(RealmGE, 1.f, ContextHandle); //Make the spec to go in the context
				GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), GetAbilitySystemComponent()); //Apply the GE
			}
		}
	}
}

//This implementation of OnBoxOverlap will need to apply damage to opposing character
/*void ABaseCharacter::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	GEngine->AddOnScreenDebugMessage(2, 2.f, FColor::Cyan, FString("BOX OVERLAP DETECTED - BASE CHARACTER"));
	//TODO - Make damage effect spec similar to how mayhem projectile does and simply apply damage to the opposing actor.
	const FDamageEffectParams DamageEffectParams = UMayhemDamageGameplayAbility::MakeDamageEffectParamsFromClassDefaults();
	AActor* SourceAvatarActor = DamageEffectParams.SourceAbilitySystemComponent->GetAvatarActor();

	if (SourceAvatarActor == OtherActor) return;

	if (!UMayhemAbilitySystemBPLibrary::IsNotFriend(SourceAvatarActor, OtherActor)) return;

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

		//TargetASC->ApplyGameplayEffectSpecToSelf(*DamageEffectSpecHandle.Data.Get()); //Other Actor applies the effect to themself
		DamageEffectParams.TargetAbilitySystemComponent = TargetASC;
		UMayhemAbilitySystemBPLibrary::ApplyDamageEffect(DamageEffectParams);
	}

	
		if (GetOwner()->ActorHasTag(TEXT("Enemy")) && OtherActor->ActorHasTag(TEXT("Enemy"))) return;

	FHitResult BoxHit;
	BoxTrace(BoxHit);

	if (BoxHit.GetActor())
	{
		if (GetOwner()->ActorHasTag(TEXT("Enemy")) && BoxHit.GetActor()->ActorHasTag(TEXT("Enemy"))) return;

		UGameplayStatics::ApplyDamage(BoxHit.GetActor(), Damage, GetInstigator()->GetController(), this, UDamageType::StaticClass());
		ExecuteGetHit(BoxHit);
		CreateFields(BoxHit.ImpactPoint);
	}
	
}*/

