// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interaction/CombatInterface.h"
#include "AbilitySystem/Data/CharacterClassInfo.h"
//#include "MayhemAbilityTypes.h"
#include "BaseCharacter.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;
class UAnimMontage;
class UBoxComponent;

/*
*	ABaseCharacter
*	
*	This class serves as a base for both player and enemy classes. It houses combined functionality that will be common to both child classes
* 
*	Main features:
* 
*		- Interfaces with gameplay ability system (GAS)
*		- Initializes core attributes that can be set via blueprints. This allows for differentiation between player/enemy types
*		- Implements basic socket information for spawning projectiles
*/

UCLASS(Abstract) //Prevent this class from being dragged into level
// Any actor using IAbilitySystemInterface interface could be used to identity another actor's GAS abilities. Note, must override it's function
class MAYHEM_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface, public ICombatInterface
{
	GENERATED_BODY()

public:
	ABaseCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override; // MUST override this function when inheriting from IAbilitySystemInterface
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
	virtual void Die(const FVector& DeathImpulse) override;
	UFUNCTION(NetMulticast, Reliable)
	virtual void MulticastHandleDeath(const FVector& DeathImpulse); //Likely not needed since I'm making SP but will follow the template
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	//Combat Interface Functions
	virtual FVector GetCombatSocketLocation_Implementation(const FGameplayTag& SocketTag) override;
	virtual bool IsDead_Implementation() const override;
	virtual AActor* GetAvatar_Implementation() override;
	virtual UAnimMontage* GetHitReactMontage_Implementation() override; //Since this was declared as blueprint native in the combat interface the _Implementation is required.
	virtual TArray<FTaggedMontage> GetAttackMontages_Implementation() override;
	virtual FTaggedMontage GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag);
	virtual int32 GetMinionCount_Implementation();
	virtual void IncrementMinionCount_Implementation(int32 Amount);
	virtual ECharacterClass GetCharacterClass_Implementation();
	virtual FOnDamageSignature& GetOnDamageSignature() override;
	virtual void SetIsBlocking_Implementation(bool bInIsBlocking);
	virtual bool GetIsBlocking_Implementation();
	virtual void SetHomingSceneComponent_Implementation(USceneComponent* SceneComponent);
	virtual USceneComponent* GetHomingSceneComponent_Implementation() const;

	UFUNCTION(BlueprintCallable)
	void SetWeaponCollision(ECollisionEnabled::Type CollisionEnabled);

	UPROPERTY(EditAnywhere, Category = "Combat")
	TArray<FTaggedMontage> AttackMontages;

	//UPROPERTY(BlueprintReadWrite, meta = (ExposeOnSpawn = true))
	//FDamageEffectParams DamageEffectParams;

	FOnDamageSignature OnDamageDelegate;

	bool bDead = false;

protected:
	//Functions
	virtual void BeginPlay() override;
	virtual void InitAbilityActorInfo();
	virtual void InitializeCoreAttributes() const;
	void AddCharacterAbilities();
	void Dissolve();
	UFUNCTION(BlueprintImplementableEvent) //Denotes this will be implemented in BP
	void StartDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);
	virtual void ApplyRealmEffects() const;

	//UFUNCTION()
	//virtual void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	//Variables
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent; //This is the ability system component that child classes need to inherit
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet; //This is the attribute set that child classes need to inherit

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UStaticMeshComponent> Weapon; //Note - might need to move this later or create a second socket so both hands are handled

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UStaticMeshComponent> Shield;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UBoxComponent> WeaponBox;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FName WeaponSocketName;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FName ShieldSocketName;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FName LeftHandSocketName;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FName RightHandSocketName;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultCoreAttributes;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MaxMovementSpeed = 300.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float BlockMovementSpeed = 125.f;

	bool bIsBlocking = false; // Currently only used by skeleton warriors to check if they should block or not

	TObjectPtr<USceneComponent> HomingSceneComponent;

	//Dissolve effects
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UMaterialInstance> DissolveMaterialInstance;
	//Note - add weapon dissolve MIs later if needed

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Class Defaults")
	ECharacterClass CharacterClass = ECharacterClass::FireMage; //Defaulting to FireMage

	//Minions
	int32 MinionCount = 0;

private:
	void ResolveMusicTempo(int32 EngageCount);

	UPROPERTY(EditAnywhere, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities; //Add these in the character BP!

	UPROPERTY(EditAnywhere, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupPassiveAbilities;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TObjectPtr<UAnimMontage> HitReactMontage;
};
