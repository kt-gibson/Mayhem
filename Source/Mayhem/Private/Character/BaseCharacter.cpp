// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BaseCharacter.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"
#include "Mayhem/Mayhem.h"

ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	GetMesh()->SetCollisionResponseToChannel(ECC_Projectile, ECR_Overlap);
	//GetMesh()->SetGenerateOverlapEvents(true); //Enable later if doing this in BP is unwieldy

	//Weapon = CreateDefaultSubobject<USkeletalMeshComponent>("Weapon");
	//Weapon->SetupAttachment(GetMesh(), FName("WeaponHandSocket"));
	//Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAnimMontage* ABaseCharacter::GetHitReactMontage_Implementation()
{
	return HitReactMontage;
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

FVector ABaseCharacter::GetCombatSocketLocation()
{
	return GetMesh()->GetSocketLocation(RightHandSocketName); //Currently only using right hand for spawning projectiles. This is for testing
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
}

