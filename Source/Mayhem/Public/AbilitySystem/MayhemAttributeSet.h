// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h" //Needed for the macros it provides
#include "MayhemAttributeSet.generated.h"

//Taken from the built in macro comments telling how to set this up
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

USTRUCT()
struct FEffectProperties
{
	GENERATED_BODY()
	FEffectProperties(){}

	FGameplayEffectContextHandle EffectContextHandle;

	UPROPERTY()
	UAbilitySystemComponent* SourceASC = nullptr;

	UPROPERTY()
	AActor* SourceAvatarActor = nullptr;

	UPROPERTY()
	AController* SourceController = nullptr;

	UPROPERTY()
	ACharacter* SourceCharacter = nullptr;

	UPROPERTY()
	UAbilitySystemComponent* TargetASC = nullptr;

	UPROPERTY()
	AActor* TargetAvatarActor = nullptr;

	UPROPERTY()
	AController* TargetController = nullptr;

	UPROPERTY()
	ACharacter* TargetCharacter = nullptr;
};

// typedef is specific to the FGameplayAttribute() signature, but TStaticFuncPtr is generic to any signature chosen
//typedef TBaseStaticDelegateInstance<FGameplayAttribute(), FDefaultDelegateUserPolicy>::FFuncPtr FAttributeFuncPtr;
//Note: This is used to map tags to attributes
template<class T> //This creates a template T of generic class type
//This creates an alias for the delegate called TStaticFuncPtr - typename TBaseStaticDelegateInstance is the UE syntax to alias this delegate function
using TStaticFuncPtr = typename TBaseStaticDelegateInstance<T, FDefaultDelegateUserPolicy>::FFuncPtr; //This line creates a function pointer

/**
 *	UMayhemAttributeSet
 *	
 *	This class handles setting replicated attributes for a given actor. It implements replication and exposes itself to GAS to handle changing attribute values (health, chaos, etc)
 * 
 */
UCLASS()
class MAYHEM_API UMayhemAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	UMayhemAttributeSet();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // This function is necessary for replicating variables. It registers them with Unreal
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	TMap<FGameplayTag, TStaticFuncPtr<FGameplayAttribute()>> TagsToAttributes; //Note: This is used to map tags to a static function pointer, which is defined in constructor as attribute accessors

	//Core attributes (Health / Resource)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Core Attributes") //Note: Gameplay Attributes are almost ALWAYS replicated - must specify a repnotify function
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, Health); //Needed to define getter, setter, initter
	//GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UMayhemAttributeSet, Health); //This uses built-in GAS macro to define a getter function

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Core Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, MaxHealth);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Chaos, Category = "Core Attributes")
	FGameplayAttributeData Chaos;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, Chaos);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxChaos, Category = "Core Attributes")
	FGameplayAttributeData MaxChaos;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, MaxChaos);

	//Damage Resistance Attributes
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_FireResist, Category = "Resistance Attributes")
	FGameplayAttributeData FireResist;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, FireResist);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ColdResist, Category = "Resistance Attributes")
	FGameplayAttributeData ColdResist;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, ColdResist);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_LightningResist, Category = "Resistance Attributes")
	FGameplayAttributeData LightningResist;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, LightningResist);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_PoisonResist, Category = "Resistance Attributes")
	FGameplayAttributeData PoisonResist;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, PoisonResist);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_PhysicalResist, Category = "Resistance Attributes")
	FGameplayAttributeData PhysicalResist;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, PhysicalResist);

	//Damage Modifying Attributes
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitChance, Category = "Damage Modifying Attributes")
	FGameplayAttributeData CriticalHitChance;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, CriticalHitChance);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitDamage, Category = "Damage Modifying Attributes")
	FGameplayAttributeData CriticalHitDamage;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, CriticalHitDamage);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitResist, Category = "Damage Modifying Attributes")
	FGameplayAttributeData CriticalHitResist;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, CriticalHitResist);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_SpellPenetration, Category = "Damage Modifying Attributes")
	FGameplayAttributeData SpellPenetration;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, SpellPenetration);

	//Background attributes - Mainly used for calculating chance based statuses such as ignite, detonate, etc.
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_IgniteChance, Category = "Background Attributes")
	FGameplayAttributeData IgniteChance;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, IgniteChance);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_IgniteDamageBonus, Category = "Background Attributes")
	FGameplayAttributeData IgniteDamageBonus;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, IgniteDamageBonus);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_IgniteSpreadChance, Category = "Background Attributes")
	FGameplayAttributeData IgniteSpreadChance;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, IgniteSpreadChance);

	//Meta Attributes - Meta attributes are not replicated so no need to build in replication code
	UPROPERTY(BlueprintReadOnly, Category = "Meta Attributes")
	FGameplayAttributeData IncomingDamage;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, IncomingDamage);

	UPROPERTY(BlueprintReadOnly, Category = "Meta Attributes")
	FGameplayAttributeData IncomingXP;
	ATTRIBUTE_ACCESSORS(UMayhemAttributeSet, IncomingXP);

	//Core attributes replication functions
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldHealth) const; //Note Reps can take 0 or 1 params and param must match datatype of variable being replicated
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const;
	UFUNCTION()
	void OnRep_Chaos(const FGameplayAttributeData& OldChaos) const;
	UFUNCTION()
	void OnRep_MaxChaos(const FGameplayAttributeData& OldMaxChaos) const;

	//Resistance attributes replication functions
	UFUNCTION()
	void OnRep_FireResist(const FGameplayAttributeData& OldFireResist) const;
	UFUNCTION()
	void OnRep_ColdResist(const FGameplayAttributeData& OldColdResist) const;
	UFUNCTION()
	void OnRep_LightningResist(const FGameplayAttributeData& OldLightningResist) const;
	UFUNCTION()
	void OnRep_PoisonResist(const FGameplayAttributeData& OldPoisonResist) const;
	UFUNCTION()
	void OnRep_PhysicalResist(const FGameplayAttributeData& OldPhysicalResist) const;

	//Damage modifying attributes replication functions
	UFUNCTION()
	void OnRep_CriticalHitChance(const FGameplayAttributeData& OldCriticalHitChance) const;
	UFUNCTION()
	void OnRep_CriticalHitDamage(const FGameplayAttributeData& OldCriticalHitDamage) const;
	UFUNCTION()
	void OnRep_CriticalHitResist(const FGameplayAttributeData& OldCriticalHitResist) const;
	UFUNCTION()
	void OnRep_SpellPenetration(const FGameplayAttributeData& OldSpellPenetration) const;
	UFUNCTION()
	void OnRep_IgniteChance(const FGameplayAttributeData& OldIgniteChance) const;
	UFUNCTION()
	void OnRep_IgniteDamageBonus(const FGameplayAttributeData& OldIgniteDamage) const;
	UFUNCTION()
	void OnRep_IgniteSpreadChance(const FGameplayAttributeData& OldIgniteSpreadChance) const;

private:
	void SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& Props) const;
	void ShowFloatingText(const FEffectProperties& Props, float Damage, bool bCriticalHit) const;
	void SendXPEvent(const FEffectProperties& Props);
	void HandleIncomingDamage(const FEffectProperties& Props);
	void HandleIncomingXP(const FEffectProperties& Props);
	void Debuff(const FEffectProperties& Props);
};
