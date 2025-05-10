#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MayhemLevelActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEnableCollision);

class UMayhemAbilitySystemBPLibrary;
class ULevelSelectWidgetController;
class UBoxComponent;

/*
	AMayhemLevelActor

	This class serves as a parent for all actors pertaining to map/world changes. It's primary purpose is to receive a broadcast from level select widget controller
	that provides this actor the map information needed to transition levels. It's kept somewhat generic so that it can be used my multiple different actor use cases.
*/
UCLASS()
class MAYHEM_API AMayhemLevelActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AMayhemLevelActor();

	UFUNCTION(BlueprintCallable)
	void SaveProgress(AActor* PlayerActor);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Misc")
	TObjectPtr<UBoxComponent> PortalBox;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Misc")
	TObjectPtr<USceneComponent> SceneComponentWrapper;

	UPROPERTY(BlueprintAssignable)
	FEnableCollision EnableCollisionDelegate;

	UPROPERTY(BlueprintReadOnly)
	TSoftObjectPtr<UWorld> MapToLoad;

	UPROPERTY(EditDefaultsOnly)
	bool bAcceptDelegateBroadcast = true;

	UPROPERTY(EditAnywhere)
	FString OverrideMapName;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleMapSelection(FString MapName);
	
	TObjectPtr<ULevelSelectWidgetController> LevelSelectWC;

};
