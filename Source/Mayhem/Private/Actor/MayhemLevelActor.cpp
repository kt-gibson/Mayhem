#include "Actor/MayhemLevelActor.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "Components/BoxComponent.h"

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

//This function is meant to reconstruct a soft object pointer for a map to load that is sent from the level select widget controller
void AMayhemLevelActor::HandleMapSelection(FSoftObjectPath Map)
{
	TSoftObjectPtr<UWorld> Level = Map.TryLoad() ? TSoftObjectPtr<UWorld>(Map) : nullptr;
	checkf(Level.IsValid(), TEXT("Failed to load level into soft object pointer - MayhemLevelActor"));
	MapToLoad = Level;
	EnableCollisionDelegate.Broadcast();
}

