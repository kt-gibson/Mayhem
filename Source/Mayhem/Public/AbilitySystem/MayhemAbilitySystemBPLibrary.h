// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Data/CharacterClassInfo.h" //This is lightweight so the include should be fine
#include "MayhemAbilitySystemBPLibrary.generated.h"

class UAbilitySystemComponent;
class UOverlayWidgetController;
class UAttributeMenuWidgetController;
class USpellMenuWidgetController;
class UAbilityInfo;
class ULoadScreenSaveGame;
class ULootMenuWidgetController;
class ULevelSelectWidgetController;
class AMayhemProjectile;

/**
 *	UMayhemAbilitySystemBPLibrary
 * 
 *	Purpose of this class is to house all necessary blueprint functions in a function library. Most will likely be static, meaning they are called without being instanced.
 */
UCLASS()
class MAYHEM_API UMayhemAbilitySystemBPLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()


public:
	/*
	*  Widget Controller
	*/

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
	static bool MakeWidgetControllerParams(const UObject* WorldContextObject, FWidgetControllerParams& OutWCParams, AMayhemHUD*& OutMayhemHUD); //MayhemHUD is a pointer passed by ref

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject")) //BlueprintPure - no execution pins, just does its logic
		static UOverlayWidgetController* GetOverlayWidgetController(const UObject* WorldContextObject); //Static functions don't have any world context so need one passed in.

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
	static UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
	static USpellMenuWidgetController* GetSpellMenuWidgetController(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
	static ULootMenuWidgetController* GetLootMenuWidgetController(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
	static ULevelSelectWidgetController* GetLevelSelectWidgetController(const UObject* WorldContextObject);

	/*
	*  Ability System Class Defaults
	*/

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|CharacterClassDefaults")
	static void InitializeDefaultAttributes(const UObject* WorldContextObject, ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC);

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|CharacterClassDefaults")
	static void InitializeDefaultAttributesFromSaveData(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, ULoadScreenSaveGame* SaveGame);

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|CharacterClassDefaults")
	static void GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, ECharacterClass CharacterClass); //Used by enemy class

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|CharacterClassDefaults")
	static UCharacterClassInfo* GetCharacterClassInfo(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|CharacterClassDefaults")
	static UAbilityInfo* GetAbilityInfo(const UObject* WorldContextObject);

	/*
	*  Effect Context Getters / Setters
	*/

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static bool IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetIsCriticalHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit); //UPARAM(ref) notes that this is a ref input for blueprint. Otherwise it will think it's output

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static bool IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetIsBlockedHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit); //UPARAM(ref) notes that this is a ref input for blueprint. Otherwise it will think it's output


	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static bool IsSuccessfulDebuff(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetIsSuccessfulDebuff(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInSuccessfulDebuff);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static float GetDebuffDamage(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetDebuffDamage(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InDamage);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static float GetDebuffDuration(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetDebuffDuration(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InDuration);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static float GetDebuffFrequency(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetDebuffFrequency(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InFrequency);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static FGameplayTag GetDamageType(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetDamageType(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InDamageType);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static FVector GetDeathImpulse(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetDeathImpulse(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FVector& InImpulse);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static FVector GetKnockbackForce(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetKnockbackForce(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FVector& InForce);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static bool IsRadialDamage(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetIsRadialDamage(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsRadialDamage);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static float GetRadialDamageInnerRadius(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetRadialDamageInnerRadius(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InInnerRadius);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static float GetRadialDamageOuterRadius(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetRadialDamageOuterRadius(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InOuterRadius);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static FVector GetRadialDamageOrigin(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetRadialDamageOrigin(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FVector& InOrigin);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static FGameplayTag GetAbilityTag(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetAbilityTag(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InAbilityTag);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static float GetChaosGain(const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetChaosGain(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InChaosGain);

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetTargetASCDamageEffectParam(UPARAM(ref) FDamageEffectParams& DamageEffectParams, UAbilitySystemComponent* TargetASC);

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayEffects")
	static void SetDamageOverrideDamageEffectParam(UPARAM(ref) FDamageEffectParams& DamageEffectParams, float InDamageOverride);

	//Note - In the attribute widget section there are additional functions housed here. May need to add those later but not dealing with attribute UI at the moment
	/*
	*  Gameplay Mechanics
	*/

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|GameplayMechanics")
	static void GetLivePlayersWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors, const TArray<AActor*>& ActorsToIgnore, float Radius, const FVector& SphereOrigin);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayMechanics")
	static bool IsNotFriend(AActor* FirstActor, AActor* SecondActor);

	UFUNCTION(BlueprintCallable, Category = "MayhemAbilitySystemBPLibrary|DamageEffect")
	static FGameplayEffectContextHandle ApplyDamageEffect(const FDamageEffectParams& DamageEffectParams);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayMechanics")
	static TArray<FRotator> EvenlySpacedRotators(const FVector& Forward, const FVector& Axis, float Spread, int32 NumRotators);

	UFUNCTION(BlueprintPure, Category = "MayhemAbilitySystemBPLibrary|GameplayMechanics")
	static TArray<FVector> EvenlyRotatedVectors(const FVector& Forward, const FVector& Axis, float Spread, int32 NumVectors);

	static int32 GetXPRewardForClassAndLevel(ECharacterClass CharacterClass, int32 CharacterLevel, const UObject* WorldContextObject);

	static void ApplyGameplayEffect(const AActor* AvatarActor, TSubclassOf<UGameplayEffect> EffectToApply, UAbilitySystemComponent* ASC, const FGameplayTag& TagToApply, float Magnitude);

	static void SpawnProjectile(const FVector& SpawnLocation, const FDamageEffectParams& DamageEffectParams, const TSubclassOf<AMayhemProjectile> ProjectileClass, bool bRandomizeTarget = false);

};
