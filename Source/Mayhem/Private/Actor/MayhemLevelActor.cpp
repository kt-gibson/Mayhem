#include "Actor/MayhemLevelActor.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "Components/BoxComponent.h"

AMayhemLevelActor::AMayhemLevelActor()
{
	PrimaryActorTick.bCanEverTick = false; //This actor should NOT need to tick

	PortalBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Portal Box"));
	PortalBox->SetupAttachment(GetDefaultAttachComponent());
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

void AMayhemLevelActor::HandleMapSelection(UWorld* Map)
{
	MapToLoad = Map;
	EnableCollisionDelegate.Broadcast();
}

