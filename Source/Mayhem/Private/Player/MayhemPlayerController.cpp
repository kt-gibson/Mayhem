// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/MayhemPlayerController.h"
#include "GameFramework/Character.h"
#include "UI/Widget/DamageTextComponent.h"
#include "Actor/MagicCircle.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"

AMayhemPlayerController::AMayhemPlayerController()
{
	bReplicates = true;
}

void AMayhemPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	UpdateMagicCircleLocation();
}

void AMayhemPlayerController::ShowMagicCircle(UMaterialInterface* DecalMaterial)
{
	if (!IsValid(MagicCircle))
	{
		MagicCircle = GetWorld()->SpawnActor<AMagicCircle>(MagicCircleClass);
		if (DecalMaterial)
		{
			MagicCircle->MagicCircleDecal->SetMaterial(0, DecalMaterial);
		}
	}
}

void AMayhemPlayerController::HideMagicCircle()
{
	if (IsValid(MagicCircle))
		MagicCircle->Destroy();
}

FVector AMayhemPlayerController::GetMagicCircleLocation()
{
	if (IsValid(MagicCircle))
		return MagicCircle->GetActorLocation();

	return FVector();
}

void AMayhemPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AMayhemPlayerController::UpdateMagicCircleLocation()
{
	if (IsValid(MagicCircle))
	{
		//Project decal from center screen to some arbitrary distance looking for blocking hits
		// Get the player's viewport size
        int32 ViewportSizeX, ViewportSizeY;
        GetViewportSize(ViewportSizeX, ViewportSizeY);

        // Calculate the center of the screen
        FVector2D ScreenCenter(ViewportSizeX / 2, ViewportSizeY / 2);

        // Get the world location and direction from the player's camera to the center of the screen
        FVector CameraWorldLocation;
        FVector CameraWorldDirection;
        DeprojectScreenPositionToWorld(ScreenCenter.X, ScreenCenter.Y, CameraWorldLocation, CameraWorldDirection);

        // Get player's location
        FVector PlayerLocation = GetPawn()->GetActorLocation();

        // Calculate end location towards the center of the screen
        FVector EndLocation = PlayerLocation + CameraWorldDirection * 10000.0f; // Assuming a far enough distance

        // Perform the line trace
        FHitResult HitResult;
		bool bHit = UKismetSystemLibrary::LineTraceSingle(
			GetWorld(),
			PlayerLocation,
			EndLocation,
			UEngineTypes::ConvertToTraceType(ECC_Visibility),
			false,
			TArray<AActor*>(),
			EDrawDebugTrace::None,
			HitResult,
			true
		);

		//This is assuming we always get a blocking hit on the visibility channel. Might even want to do a custom channel to make sure it only paints on floor
		if (bHit)
			MagicCircle->SetActorLocation(HitResult.Location);
	}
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