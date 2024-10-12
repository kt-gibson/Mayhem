#include "Actor/MayhemInteractionActor.h"
#include "Components/SphereComponent.h"
#include "EnhancedInputComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/PlayerController.h"
#include "Character/FireMage.h"
#include "UI/Widget/MayhemUserWidget.h"
//#include "Interaction/PlayerInterface.h"
#include "Blueprint/UserWidget.h"
//#include "Components/CanvasPanelSlot.h"

AMayhemInteractionActor::AMayhemInteractionActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneComponentWrapper = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Component Wrapper"));
	SceneComponentWrapper->SetupAttachment(GetRootComponent());

	SphereCollider = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere Collider"));
	SphereCollider->SetupAttachment(SceneComponentWrapper);

	OverheadTextWidget = CreateDefaultSubobject<UWidgetComponent>("Overhead Text");
	OverheadTextWidget->SetupAttachment(SceneComponentWrapper);

	SphereCollider->OnComponentBeginOverlap.AddDynamic(this, &AMayhemInteractionActor::OnPlayerEnter);
	SphereCollider->OnComponentEndOverlap.AddDynamic(this, &AMayhemInteractionActor::OnPlayerExit);
}

void AMayhemInteractionActor::OnPlayerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//Optional - Add an interface check on Player Interface if I want this further filtered
	if (APlayerController* PlayerController = Cast<APlayerController>(Cast<AFireMage>(OtherActor)->GetController()))
	{
		MayhemPlayerController = PlayerController; //Store for use in interaction menu
		if (UEnhancedInputComponent* MayhemInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			MayhemInputComponent->BindAction(InteractionIA, ETriggerEvent::Triggered, this, &AMayhemInteractionActor::OpenInteractionMenu);
		}
	}
}

void AMayhemInteractionActor::OnPlayerExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	//Optional - Add an interface check on Player Interface if I want this further filtered
	if (APlayerController* PlayerController = Cast<APlayerController>(Cast<AFireMage>(OtherActor)->GetController()))
	{
		if (UEnhancedInputComponent* MayhemInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			MayhemInputComponent->ClearActionBindings();
		}
	}
}

void AMayhemInteractionActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMayhemInteractionActor::OpenInteractionMenu()
{
	if (MenuWidgetClass && MayhemPlayerController)
	{
		MenuWidget = Cast<UMayhemUserWidget>(CreateWidget<UUserWidget>(GetWorld(), MenuWidgetClass));

		if (MenuWidget)
		{
			MenuWidget->AddToViewport();
			FVector2D Position = FVector2D(
				(GEngine->GameViewport->Viewport->GetSizeXY().X - MenuWidget->GetDesiredSize().X) / 2,
				(GEngine->GameViewport->Viewport->GetSizeXY().Y - MenuWidget->GetDesiredSize().Y) / 2
			);
			MenuWidget->SetPositionInViewport(Position);

			/*if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(MenuWidget->Slot))
			{
				// This is wrong. Doesn't reposition correctly
				//TODO: Set the input mode to UI only, show the cursor, set flag indicating menu is open to handle destroying when input button pressed again
				//Also disable/enable overhead text based on whether player is overlapping
				CanvasSlot->SetPosition(FVector2D(
					(GEngine->GameViewport->Viewport->GetSizeXY().X - MenuWidget->GetDesiredSize().X) / 2,
					(GEngine->GameViewport->Viewport->GetSizeXY().Y - MenuWidget->GetDesiredSize().Y) / 2
				));
			}*/
		}
	}
}
