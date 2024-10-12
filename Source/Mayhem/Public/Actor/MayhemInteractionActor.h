#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MayhemInteractionActor.generated.h"

class USphereComponent;
class UWidgetComponent;
class UUserWidget;
class UInputAction;
class UMayhemUserWidget;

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

protected:
	virtual void BeginPlay() override;

private:
	void OpenInteractionMenu();
	void SetInputModeGameUI();
	void SetInputModeGameOnly();

	TObjectPtr<APlayerController> MayhemPlayerController;

	TObjectPtr<UMayhemUserWidget> MenuWidget;

	bool bMenuIsOpen = false;

};
