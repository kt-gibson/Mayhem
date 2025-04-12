// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MayhemBeamSpell.h"
#include "Kismet/GameplayStatics.h"
#include "Interaction/EnemyInterface.h"
#include "Kismet/KismetSystemLibrary.h"

//Historic function in case needed for reference. Clean up close to release.
/*void UMayhemBeamSpell::MultiLineXYTrace(const FVector& CenterLocation, const FVector& ForwardVector, int32 NumPoints, float DistanceFromCenter)
{
    UWorld* World = GetWorld();

    // Get the player controller
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);

    // Get the player's viewport size
    int32 ViewportSizeX, ViewportSizeY;
    PlayerController->GetViewportSize(ViewportSizeX, ViewportSizeY);

    // Calculate the center of the screen
    FVector2D ScreenCenter(ViewportSizeX / 2, ViewportSizeY / 2);

    // Get the world location and direction from the player's camera to the center of the screen
    FVector CameraWorldLocation;
    FVector CameraWorldDirection;
    PlayerController->DeprojectScreenPositionToWorld(ScreenCenter.X, ScreenCenter.Y, CameraWorldLocation, CameraWorldDirection);

	// Calculate the angle step between points
	float AngleStep = 360.0f / NumPoints;
	// Log unique actors hit
	TSet<AActor*> UniqueActorsHit;

	// Iterate over each point and project a line trace
	for (int32 i = 0; i < NumPoints; ++i)
	{
		// Calculate the angle for this point
		float Angle = FMath::DegreesToRadians(AngleStep * i);

		// Calculate direction vector for this point
		FVector PointDirection = FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.0f);

		// Calculate point location from center
		FVector PointLocation = CenterLocation + PointDirection * DistanceFromCenter;

		// Calculate end location for this trace
		FVector EndLocation = PointLocation + ForwardVector * 10000.0f; // Assuming a far enough distance

		// Perform the line trace
		TArray<FHitResult> OutHits;
		UKismetSystemLibrary::LineTraceMulti(
			World,
			PointLocation,
			EndLocation,
			UEngineTypes::ConvertToTraceType(ECC_Visibility),
			false, TArray<AActor*>(),
			EDrawDebugTrace::ForDuration,
			OutHits,
			true);

		for (const FHitResult& HitResult : OutHits)
		{
			if (HitResult.bBlockingHit)
			{
				AActor* HitActor = HitResult.GetActor();
				if (HitActor && !UniqueActorsHit.Contains(HitActor))
				{
					UniqueActorsHit.Add(HitActor);
					UE_LOG(LogTemp, Warning, TEXT("Hit Actor: %s"), *HitActor->GetName());
				}
			}
		}
	}
}*/

/*
* This function projects by default a 4x4 'square' of individual line traces, mimicing a long distance box trace.
* It will collect all unique hits into one single TArray of hit actors, which will be used in BluePrint to apply relevant damage/effects.
* 
* Note - this was opted for as doing a sweep/trace with a box/cylinder was proving unwielding and extremely buggy.
*/
void UMayhemBeamSpell::MultiLineBeamTrace(const FVector& CenterLocation, const FVector& ForwardVector, TArray<AActor*>& OutHitActors, int32 NumXYPoints, int32 NumZPoints, float DistanceFromCenter)
{
	// Get the world object. Just assuming it's valid as it being null would represent a serious problem.
	UWorld* World = GetWorld();

	// Calculate the angle step between points along XY plane
	float AngleStepXY = 360.0f / NumXYPoints;

	// Calculate the height step between points along Z axis
	float HeightStep = DistanceFromCenter / (NumZPoints - 1);

	// Iterate over each point along XY plane
	for (int32 i = 0; i < NumXYPoints; ++i)
	{
		// Calculate the angle for this point along XY plane
		float AngleXY = FMath::DegreesToRadians(AngleStepXY * i);

		// Calculate direction vector for this point along XY plane
		FVector PointDirectionXY = FVector(FMath::Cos(AngleXY), FMath::Sin(AngleXY), 0.0f);

		// Iterate over each point along Z axis
		for (int32 j = 0; j < NumZPoints; ++j)
		{
			// Calculate Z offset for this point
			float ZOffset = HeightStep * j;

			// Calculate point location from center
			FVector PointLocation = CenterLocation + PointDirectionXY * DistanceFromCenter;
			PointLocation.Z += ZOffset;

			// Calculate end location for this trace
			FVector EndLocation = PointLocation + ForwardVector * 10000.0f; // Assuming a far enough distance

			// Perform the line trace
			TArray<FHitResult> OutHits;

			UKismetSystemLibrary::LineTraceMulti(
				World,
				PointLocation,
				EndLocation,
				UEngineTypes::ConvertToTraceType(ECC_Visibility),
				false,
				TArray<AActor*>(),
				//EDrawDebugTrace::ForDuration,
				EDrawDebugTrace::None,
				OutHits,
				true);

			// Log unique actors hit - Make sure hit actor implements the combat interface
			for (const FHitResult& HitResult : OutHits)
			{
				AActor* HitActor = HitResult.GetActor();
				//Only include actors that implement the enemy interface, meaning they are actual enemies
				if (HitActor && HitActor->Implements<UEnemyInterface>() && !OutHitActors.Contains(HitActor))
				{
					OutHitActors.Add(HitActor);
					//UE_LOG(LogTemp, Warning, TEXT("Hit Actor: %s"), *HitActor->GetName());
				}
			}
		}
	}
}

//This function will trace a box in a line towards center screen at the angle player is looking.
void UMayhemBeamSpell::MultiBoxBeamTrace(TArray<AActor*>& OutHitActors, FVector BoxExtent)
{
	int32 SizeX;
	int32 SizeY;
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0); //Going to let game crash if this is null

	PlayerController->GetViewportSize(SizeX, SizeY);
	FVector2D CenterLocation(SizeX / 2, SizeY / 2);
	FVector CenterWorldLocation;
	FVector CenterWorldDirection;

	bool bScreenToWorld = PlayerController->DeprojectScreenPositionToWorld(CenterLocation.X, CenterLocation.Y, CenterWorldLocation, CenterWorldDirection);

	if (bScreenToWorld)
	{
		FVector Start = CenterWorldLocation;
		FVector Target = Start + CenterWorldDirection * 5000.f;
		TArray<AActor*> ActorsToIgnore;
		ActorsToIgnore.Add(GetAvatarActorFromActorInfo());
		TArray<FHitResult> OutHits;

		//Do the multi box trace
		UKismetSystemLibrary::BoxTraceMulti(this,
			Start,
			Target,
			BoxExtent,
			FRotator::ZeroRotator,
			UEngineTypes::ConvertToTraceType(ECC_Visibility),
			false,
			ActorsToIgnore,
			//EDrawDebugTrace::ForDuration,
			EDrawDebugTrace::None,
			OutHits,
			true);

		//Loop through hits and add unique results to OutHitActors
		for (const FHitResult& HitResult : OutHits)
		{
			AActor* HitActor = HitResult.GetActor();
			//Only include actors that implement the enemy interface, meaning they are actual enemies
			if (HitActor && HitActor->Implements<UEnemyInterface>() && !OutHitActors.Contains(HitActor))
			{
				OutHitActors.Add(HitActor);
				UE_LOG(LogTemp, Warning, TEXT("Hit Actor: %s"), *HitActor->GetName());
			}
		}
	}
}
