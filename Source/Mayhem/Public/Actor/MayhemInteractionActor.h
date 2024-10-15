#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MayhemInteractionActor.generated.h"

class USphereComponent;
class UWidgetComponent;
class UUserWidget;
class UInputAction;
class UMayhemUserWidget;
class ULevelSelectWidgetController;
class UMayhemWidgetController;

UENUM(BlueprintType)
enum class EControllerClass : uint8
{
	None,
	Level,
	Loot
};

UCLASS()
class MAYHEM_API AMayhemInteractionActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AMayhemInteractionActor();

	UFUNCTION()
	void OnPlayerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnPlayerExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	//This function is meant to be overridden in blueprint so that each actor can specify its own custom logic
	UFUNCTION(BlueprintImplementableEvent, Category = "Custom Events")
	void HandleReceiveInteractionEvent();
	UFUNCTION(BlueprintCallable, Category = "Custom Events")
	void DisableInteraction();
	UFUNCTION(BlueprintCallable, Category = "UI")
	void CloseMenu();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Misc")
	TObjectPtr<USphereComponent> SphereCollider;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Misc")
	TObjectPtr<USceneComponent> SceneComponentWrapper;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> MenuWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UWidgetComponent> OverheadTextWidget;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractionIA;

	UPROPERTY(EditDefaultsOnly, Category = "Widget Controller")
	EControllerClass ControllerClass = EControllerClass::None;

protected:
	virtual void BeginPlay() override;

private:
	void OpenInteractionMenu();
	void SetInputModeGameUI();
	void SetInputModeGameOnly();
	void GetWidgetController();

	TObjectPtr<APlayerController> MayhemPlayerController;

	TObjectPtr<UMayhemUserWidget> MenuWidget;

	bool bMenuIsOpen = false;

	TObjectPtr<UMayhemWidgetController> WidgetController;

};
