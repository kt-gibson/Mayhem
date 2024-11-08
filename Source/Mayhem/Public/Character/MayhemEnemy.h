// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "Interaction/EnemyInterface.h"
#include "MayhemEnemy.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAbilityCompleteSignature);

class UWidgetComponent;
class UBehaviorTree;
class AMayhemAIController;
class AFireMage;

/**
 * 
 */
UCLASS()
class MAYHEM_API AMayhemEnemy : public ABaseCharacter, public IEnemyInterface
{
	GENERATED_BODY()

public:
	AMayhemEnemy();
	virtual void PossessedBy(AController* NewController) override;
	void HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount);
	virtual void Die(const FVector& DeathImpulse) override;
	virtual void SetCombatTarget_Implementation(AActor* InCombatTarget) override; //From EnemyInterface - requires _Implementation since overriding base blueprint native implementation
	virtual AActor* GetCombatTarget_Implementation() const override; //From EnemyInterface - requires _Implementation since overriding base blueprint native implementation
	virtual int32 GetPlayerLevel_Implementation() override;
	virtual void SetMovementSpeed_Implementation(ESpeed Speed) override;
	virtual void GetIdealRange_Implementation(float& AttackRadius, float& DefendRadius) override;
	virtual void SetPointOfInterest_Implementation(FVector InPointOfInterest) override;
	virtual FVector GetPointOfInterest_Implementation() const override;

	//Health delegate variables
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnHealthChanged;
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnMaxHealthChanged;

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	bool bHitReacting = false;
	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	float BaseWalkSpeed = 250.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float LifeSpan = 5.f;
	UPROPERTY(BlueprintReadWrite, Category = "Combat")
	TObjectPtr<AActor> CombatTarget;

	UPROPERTY(BlueprintReadWrite, Category = "Combat")
	FVector PointOfInterest;

	UPROPERTY(EditDefaultsOnly)
	float DefaultAttackRadius = 150.f;

	UPROPERTY(EditDefaultsOnly)
	float DefaultDefendRadius = 350.f;

	UPROPERTY(BlueprintReadWrite)
	bool bIsEnraged = false;

	//AI
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnAbilityCompleteSignature OnAbilityCompleteDelegate;

protected:
	virtual void BeginPlay() override;
	virtual void InitAbilityActorInfo() override;
	virtual void InitializeCoreAttributes() const override;

	//UFUNCTION()
	//virtual void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Class Defaults")
	int32 Level = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;

	//AI
	UPROPERTY()
	TObjectPtr<AMayhemAIController> MayhemAIController;
	
};
