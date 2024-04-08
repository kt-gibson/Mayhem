// Fill out your copyright notice in the Description page of Project Settings.


#include "Checkpoint/Checkpoint.h"
#include "Components/SphereComponent.h"
//#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Interaction/PlayerInterface.h"
#include "Mayhem/MayhemGameModeBase.h"
#include "Kismet/GameplayStatics.h"

ACheckpoint::ACheckpoint(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	CheckpointMesh = CreateDefaultSubobject<UStaticMeshComponent>("CheckpointMesh");
	CheckpointMesh->SetupAttachment(GetRootComponent());
	CheckpointMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CheckpointMesh->SetCollisionResponseToAllChannels(ECR_Block);

	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	Sphere->SetupAttachment(GetRootComponent());
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	Sphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	LeftEye = CreateDefaultSubobject<UNiagaraComponent>("LeftEye");
	LeftEye->SetupAttachment(CheckpointMesh);
	LeftEye->bAutoActivate = false;

	RightEye = CreateDefaultSubobject<UNiagaraComponent>("RightEye");
	RightEye->SetupAttachment(CheckpointMesh);
	RightEye->bAutoActivate = false;
}

void ACheckpoint::LoadActor_Implementation()
{
	if (bReached)
	{
		Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		LeftEye->Activate();
		RightEye->Activate();
	}
}

//This sphere overlap function will activate the checkpoint Niagara FX and save progress
void ACheckpoint::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->Implements<UPlayerInterface>())
	{
		bReached = true;

		if (AMayhemGameModeBase* MayhemGM = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(this)))
		{
			MayhemGM->SaveWorldState(GetWorld());
		}

		IPlayerInterface::Execute_SaveProgress(OtherActor, PlayerStartTag);
		Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		LeftEye->Activate();
		RightEye->Activate();
	}
}

void ACheckpoint::BeginPlay()
{
	Super::BeginPlay();

	Sphere->OnComponentBeginOverlap.AddDynamic(this, &ACheckpoint::OnSphereOverlap);
}
