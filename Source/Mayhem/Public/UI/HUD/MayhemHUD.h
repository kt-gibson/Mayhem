// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MayhemHUD.generated.h"

class UMayhemUserWidget;
class UOverlayWidgetController;
class UAbilitySystemComponent;
class UAttributeSet;
class UAttributeMenuWidgetController;
struct FWidgetControllerParams;
class USpellMenuWidgetController;
class ULootMenuWidgetController;
class ULevelSelectWidgetController;

/**
 *	AMayhemHUD
 * 
 *	This class contains the necessary widget controllers responsible for updating the HUD
 */
UCLASS()
class MAYHEM_API AMayhemHUD : public AHUD
{
	GENERATED_BODY()
	
public:

	UOverlayWidgetController* GetOverlayWidgetController(const FWidgetControllerParams& WCParams);
	UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const FWidgetControllerParams& WCParams);
	USpellMenuWidgetController* GetSpellMenuWidgetController(const FWidgetControllerParams& WCParams);
	ULootMenuWidgetController* GetLootMenuWidgetController(const FWidgetControllerParams& WCParams);
	ULevelSelectWidgetController* GetLevelSelectWidgetController(const FWidgetControllerParams& WCParams);

	void InitOverlay(APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS);

protected:
	

private:
	UPROPERTY()
	TObjectPtr<UMayhemUserWidget> OverlayWidget;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UMayhemUserWidget> OverlayWidgetClass;

	UPROPERTY()
	TObjectPtr<UOverlayWidgetController> OverlayWidgetController;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UOverlayWidgetController> OverlayWidgetControllerClass; //Needed by NewObject call

	UPROPERTY()
	TObjectPtr<UAttributeMenuWidgetController> AttributeMenuWidgetController;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAttributeMenuWidgetController> AttributeMenuWidgetControllerClass;

	UPROPERTY()
	TObjectPtr<USpellMenuWidgetController> SpellMenuWidgetController;
	UPROPERTY(EditAnywhere)
	TSubclassOf<USpellMenuWidgetController> SpellMenuWidgetControllerClass;

	UPROPERTY()
	TObjectPtr<ULootMenuWidgetController> LootMenuWidgetController;
	UPROPERTY(EditAnywhere)
	TSubclassOf<ULootMenuWidgetController> LootMenuWidgetControllerClass;

	UPROPERTY()
	TObjectPtr<ULevelSelectWidgetController> LevelSelectWidgetController;
	UPROPERTY(EditAnywhere)
	TSubclassOf<ULevelSelectWidgetController> LevelSelectWidgetControllerClass;
};
