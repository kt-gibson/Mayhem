#include "Actor/MayhemInteractionActor.h"
#include "Components/SphereComponent.h"
#include "EnhancedInputComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/PlayerController.h"
#include "Character/FireMage.h"
#include "UI/Widget/MayhemUserWidget.h"
#include "Blueprint/UserWidget.h"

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

	//Final TODO: Need to have this class listen for a delegate broadcast from the controller that says DO NOT ALLOW THIS OPEN AFTER USER PICKS A LEVEL
}

void AMayhemInteractionActor::OnPlayerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//Optional - Add an interface check on Player Interface if I want this further filtered
	if (APlayerController* PlayerController = Cast<APlayerController>(Cast<AFireMage>(OtherActor)->GetController()))
	{
		MayhemPlayerController = PlayerController; //Store for use in interaction menu
		if (UEnhancedInputComponent* MayhemInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			OverheadTextWidget->SetVisibility(true);
			MayhemInputComponent->BindAction(InteractionIA, ETriggerEvent::Started, this, &AMayhemInteractionActor::OpenInteractionMenu);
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
			OverheadTextWidget->SetVisibility(false);
			MayhemInputComponent->ClearActionBindings();
		}

		if (MenuWidget && bMenuIsOpen)
		{
			MenuWidget->RemoveFromParent();
			SetInputModeGameOnly();
			bMenuIsOpen = false;
		}
	}
}

void AMayhemInteractionActor::BeginPlay()
{
	Super::BeginPlay();
	
	OverheadTextWidget->SetVisibility(false);
}

void AMayhemInteractionActor::OpenInteractionMenu()
{
	if (bMenuIsOpen)
	{
		MenuWidget->RemoveFromParent();
		bMenuIsOpen = false;

		if (MayhemPlayerController)
		{
			SetInputModeGameOnly();
		}
		OverheadTextWidget->SetVisibility(true);
	}
	else
	{
		if (MenuWidgetClass && MayhemPlayerController)
		{
			MenuWidget = Cast<UMayhemUserWidget>(CreateWidget<UUserWidget>(GetWorld(), MenuWidgetClass));

			//Add the menu to viewport, set its alignment to 0.5, 0.5 so it draws from center, and then set its position to center viewport
			if (MenuWidget)
			{
				MenuWidget->AddToViewport();

				const FVector2D WidgetCenter = MenuWidget->GetDesiredSize() * 0.5f;
				const FVector2D Alignment = FVector2D(0.5f, 0.5f);
				FVector2D ViewportSize;
				GEngine->GameViewport->GetViewportSize(ViewportSize);
				const FVector2D ViewportCenter = ViewportSize * 0.5f;

				MenuWidget->SetAlignmentInViewport(Alignment);
				MenuWidget->SetPositionInViewport(ViewportCenter - WidgetCenter);

				//Set the input mode to UI only, show the cursor, set flag indicating menu is open to handle destroying when input button pressed again
				SetInputModeGameUI();
				OverheadTextWidget->SetVisibility(false);
				bMenuIsOpen = true;
			}
		}
	}
}

void AMayhemInteractionActor::SetInputModeGameUI()
{
	FInputModeGameAndUI InputModeUI;
	InputModeUI.SetWidgetToFocus(MenuWidget->TakeWidget());
	InputModeUI.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	MayhemPlayerController->SetInputMode(InputModeUI);
	MayhemPlayerController->bShowMouseCursor = true;
}

void AMayhemInteractionActor::SetInputModeGameOnly()
{
	FInputModeGameOnly GameOnlyInputMode;
	MayhemPlayerController->SetInputMode(GameOnlyInputMode);
	MayhemPlayerController->bShowMouseCursor = false;
}
