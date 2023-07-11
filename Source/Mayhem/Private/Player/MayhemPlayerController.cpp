// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/MayhemPlayerController.h"
#include "GameFramework/Character.h"
#include "UI/Widget/DamageTextComponent.h"

AMayhemPlayerController::AMayhemPlayerController()
{
	bReplicates = true;
}

void AMayhemPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AMayhemPlayerController::ShowDamageNumber_Implementation(float DamageAmount, ACharacter* TargetCharacter, bool bCriticalHit)
{
	//Note: IsValid checks for nullptr AND pending kill. Since a character could be pending kill should use this. Regular check on DamageTextComponentClass is fine since it won't pend kill
	if (IsValid(TargetCharacter) && DamageTextComponentClass)
	{
		UDamageTextComponent* DamageText = NewObject<UDamageTextComponent>(TargetCharacter, DamageTextComponentClass);
		DamageText->RegisterComponent(); //This is also buried in create default sub object, however since this is dynamic, need to register on creation
		//These two lines allow the text to spawn on target character location and then detach so it doesn't follow around
		DamageText->AttachToComponent(TargetCharacter->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		DamageText->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		DamageText->SetDamageText(DamageAmount, bCriticalHit);
	}
}