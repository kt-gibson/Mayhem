// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/Data/CardData.h"
#include "MayhemAbilitySystemComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FAbilitiesGiven); //Delegate broadcast when abilities are given to actor
DECLARE_DELEGATE_OneParam(FForEachAbility, const FGameplayAbilitySpec&); //Delegate used inside a loop from function ForEachAbility to broadcast ability info for each ability
DECLARE_MULTICAST_DELEGATE_ThreeParams(FAbilityStatusChanged, const FGameplayTag& /*AbilityTag*/, const FGameplayTag& /*StatusTag*/, int32 /*AbilityLevel*/);
DECLARE_MULTICAST_DELEGATE_FourParams(FAbilityEquipped, const FGameplayTag& /*AbilityTag*/, const FGameplayTag& /*Status*/, const FGameplayTag& /*Slot*/, const FGameplayTag& /*PrevSlot*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FDeactivatePassiveAbility, const FGameplayTag& /*AbilityTag*/);
DECLARE_DELEGATE_OneParam(FOnRequestEffectInfoSignature, TArray<float>&);

class ULoadScreenSaveGame;
class USpellLevelUpInfo;

/**
 *	UMayhemAbilitySystemComponent
 * 
 *	This class implements the ability system component for the project, allowing any character that interfaces with this to interact with GAS
 * 
 *	Main features:
 *		- Handles input binding that will invoke delegate calls to apply / activate a specific ability
 *		- Assists character classes in giving abilities to a specific character based on blueprint definition
 * 
 */
UCLASS()
class MAYHEM_API UMayhemAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	FAbilitiesGiven AbilitiesGivenDelegate;
	FAbilityStatusChanged AbilityStatusChangedDelegate;
	FAbilityEquipped AbilityEquippedDelegate;
	FDeactivatePassiveAbility DeactivatePassiveAbility;
	FOnRequestEffectInfoSignature RequestEffectInfoDelegate;

	void AbilityActorInfoSet();

	void AddCharacterAbilitiesFromSaveData(ULoadScreenSaveGame* SaveData);
	void AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbilities);
	void AddCharacterPassiveAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupPassiveAbilities);
	bool bStartupAbilitiesGiven = false;

	void AbilityInputTagPressed(const FGameplayTag& InputTag);
	void AbilityInputTagHeld(const FGameplayTag& InputTag);
	void AbilityInputTagReleased(const FGameplayTag& InputTag);
	void ForEachAbility(const FForEachAbility& Delegate);
	void AddToSpellXP(int32 InSpellXP, const USpellLevelUpInfo* SpellLevelUpInfo);

	static FGameplayTag GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetStatusFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	FGameplayTag GetStatusFromAbilityTag(const FGameplayTag& AbilityTag);
	FGameplayTag GetInputTagFromAbilityTag(const FGameplayTag& AbilityTag);
	bool IsPassiveAbility(const FGameplayAbilitySpec& Spec) const;

	FGameplayAbilitySpec* GetSpecFromAbilityTag(const FGameplayTag& AbilityTag);

	void UpdateAbilityStatuses(int32 Level);

	UFUNCTION(Server, Reliable)
	void ServerSpendSpellPoint(const FGameplayTag& AbilityTag);

	UFUNCTION(Server, Reliable)
	void ServerEquipAbility(const FGameplayTag& AbilityTag, const FGameplayTag& Slot);

	void ClientEquipAbility(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot);

	bool GetDescriptionsByAbilityTag(const FGameplayTag& AbilityTag, FString& OutDescription, FString& OutNextLevelDescription);

	void ClearSlot(FGameplayAbilitySpec* Spec);
	void ClearAbilitiesOfSlot(const FGameplayTag& Slot);
	static bool AbilityHasSlot(FGameplayAbilitySpec* Spec, const FGameplayTag& Slot);

	//Loot system based functions
	void GetDescriptionByAbilityTag(const FGameplayTag& AbilityTag, FString& OutTitle, FString& OutDescription);
	void GrantNewAbility(TSubclassOf<UGameplayAbility> AbilityToGive, const FGameplayTag& AbilityTag, float Level = 1.f);
	void GrantNewPerk(TSubclassOf<UGameplayAbility> PerkToGive, const FGameplayTag& PerkTag, const FPackagedCardData& InCardData, float Level = 1.f);
	void UpgradePerk(TSubclassOf<UGameplayAbility> PerkToGive, const FGameplayTag& PerkTag, float Level = 1.f);

	bool RemovePerkByTag(const FGameplayTag& PerkToRemove);

	void AddToXPModifiers(float InXPModifier);
	void AddToMaxLevelCap(const FGameplayTag& AbilityTag, float InCapRaiseAmount);
	void AddToMaxLevelCaps(float InCapRaiseAmount);
	bool HasAbility(const FGameplayTag& AbilityTag);
	
protected:
	void EffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle);

	UFUNCTION(Client, Reliable)
	void ClientUpdateAbilityStatus(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel);
};
