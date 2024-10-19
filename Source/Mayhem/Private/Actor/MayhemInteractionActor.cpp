#include "Actor/MayhemInteractionActor.h"
#include "Components/SphereComponent.h"
#include "EnhancedInputComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/PlayerController.h"
#include "Character/FireMage.h"
#include "UI/Widget/MayhemUserWidget.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "UI/WidgetController/LevelSelectWidgetController.h"
#include "UI/WidgetController/LootMenuWidgetController.h"
//#include "UI/WidgetController/MayhemWidgetController.h"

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
	//Note: This is now necessary as enemy characters can get through these guard checks and cause actual engine crashes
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
	//Note: This is now necessary as enemy characters can get through these guard checks and cause actual engine crashes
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

//This function is called by blueprints and is meant to disable all further interactions if desired.
void AMayhemInteractionActor::DisableInteraction()
{
	if (MenuWidget && bMenuIsOpen)
	{
		MenuWidget->RemoveFromParent();
		SetInputModeGameOnly();
		bMenuIsOpen = false;
	}

	if (MayhemPlayerController)
	{
		if (UEnhancedInputComponent* MayhemInputComponent = Cast<UEnhancedInputComponent>(MayhemPlayerController->InputComponent))
		{
			OverheadTextWidget->SetVisibility(false);
			MayhemInputComponent->ClearActionBindings();
		}
	}
	
	SphereCollider->OnComponentBeginOverlap.RemoveDynamic(this, &AMayhemInteractionActor::OnPlayerEnter);
	SphereCollider->OnComponentEndOverlap.RemoveDynamic(this, &AMayhemInteractionActor::OnPlayerExit);
	SphereCollider->SetGenerateOverlapEvents(false);
}

void AMayhemInteractionActor::CloseMenu()
{
	if (MenuWidget && bMenuIsOpen)
	{
		MenuWidget->RemoveFromParent();
		SetInputModeGameOnly(); //Assuming player controller is valid. It really should be
		bMenuIsOpen = false;
		OverheadTextWidget->SetVisibility(true);
	}
}

void AMayhemInteractionActor::BeginPlay()
{
	Super::BeginPlay();
	
	OverheadTextWidget->SetVisibility(false);

	//Get the widget controller specified in the blueprint enum selection. If NONE, nothing will get set so beware nullptrs!
	//This keeps the overall logic generic so that the actor isn't firmly tied to a controller class
	GetWidgetController();

	//Get the controller and bind to its interaction event delegate. This is meant to trigger the blueprint implementable event to be handled per subclass actor.
	WidgetController->ReceiveInteractionDelegate.AddLambda([this]()
		{
			HandleReceiveInteractionEvent();
		});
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

void AMayhemInteractionActor::GetWidgetController()
{
	switch (ControllerClass)
	{
		case EControllerClass::Level:
			WidgetController = UMayhemAbilitySystemBPLibrary::GetLevelSelectWidgetController(this);
			break;

		case EControllerClass::Loot:
			WidgetController = UMayhemAbilitySystemBPLibrary::GetLootMenuWidgetController(this);
			break;
	}
}
