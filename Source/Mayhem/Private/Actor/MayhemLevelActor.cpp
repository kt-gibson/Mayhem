#include "Actor/MayhemLevelActor.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "Components/BoxComponent.h"
#include "Mayhem/MayhemGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Interaction/PlayerInterface.h"

AMayhemLevelActor::AMayhemLevelActor()
{
	PrimaryActorTick.bCanEverTick = false; //This actor should NOT need to tick

	SceneComponentWrapper = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Component Wrapper"));
	SceneComponentWrapper->SetupAttachment(GetDefaultAttachComponent());

	PortalBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Portal Box"));
	PortalBox->SetupAttachment(SceneComponentWrapper);
	PortalBox->SetGenerateOverlapEvents(false);
}

void AMayhemLevelActor::SaveProgress(AActor* PlayerActor)
{
	if (PlayerActor->Implements<UPlayerInterface>())
	{
		AMayhemGameModeBase* MayhemGM = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(this)); //Ignoring checks because this should be valid.

		IPlayerInterface::Execute_SaveProgress(PlayerActor, FName()); //Trying empty FName here to see if it still saves. Honestly don't care about player start tags anymore
	}
}

void AMayhemLevelActor::BeginPlay()
{
	Super::BeginPlay();
	
	//TODO: 1. Get the widget controller and then 2. Bind the delegate
	LevelSelectWC = UMayhemAbilitySystemBPLibrary::GetLevelSelectWidgetController(this);

	if (LevelSelectWC)
	{
		LevelSelectWC->SendMapToActorDelegate.AddUniqueDynamic(this, &ThisClass::HandleMapSelection);
	}
}

//This function takes a map name from a delegate broadcast and calls the game mode to determine the correct level to load. Note this can fail on nullptr if names are wrong.
void AMayhemLevelActor::HandleMapSelection(FString MapName)
{
	if (!bAcceptDelegateBroadcast) return; // Some instances of this actor will be a player exit with no selection needed. Don't bother with the delegate handling if this is the case

	AMayhemGameModeBase* MayhemGM = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(this)); //Ignoring checks because this should be valid.
	TSoftObjectPtr<UWorld> World = OverrideMapName.IsEmpty() ? MayhemGM->GetMapToLoad(MapName) : MayhemGM->GetMapToLoad(OverrideMapName);

	MapToLoad = World;
	EnableCollisionDelegate.Broadcast();
}

