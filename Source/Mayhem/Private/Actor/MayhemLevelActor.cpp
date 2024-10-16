#include "Actor/MayhemLevelActor.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "Components/BoxComponent.h"
#include "Mayhem/MayhemGameModeBase.h"
#include "Kismet/GameplayStatics.h"

AMayhemLevelActor::AMayhemLevelActor()
{
	PrimaryActorTick.bCanEverTick = false; //This actor should NOT need to tick

	SceneComponentWrapper = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Component Wrapper"));
	SceneComponentWrapper->SetupAttachment(GetDefaultAttachComponent());

	PortalBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Portal Box"));
	PortalBox->SetupAttachment(SceneComponentWrapper);
	PortalBox->SetGenerateOverlapEvents(false);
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
	AMayhemGameModeBase* MayhemGM = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(this));
	TSoftObjectPtr<UWorld> TestWorld = MayhemGM->GetMapToLoad(MapName);

	MapToLoad = TestWorld;
	EnableCollisionDelegate.Broadcast();
}

