// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/ExecCalc/ExecCalc_Damage.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "MayhemGameplayTags.h"
#include "MayhemAbilityTypes.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"

//Raw internal struct. Not exposed to reflection system (Also why F isn't at the start of the name)
struct MayhemDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(FireResist); //This uses macro magic to create an FProperty and FGameplayEffectAttributeCaptureDefinition variable

	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitDamage);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitResist);

	MayhemDamageStatics()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, FireResist, Target, false); //This uses macro magic to define an attribute capture def - Needs class, attribute, source/target, bool on whether to snapshot

		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitChance, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitDamage, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitResist, Target, false);
	}
};

static const MayhemDamageStatics& DamageStatics()
{
	static MayhemDamageStatics DStatics;
	return DStatics;
}

UExecCalc_Damage::UExecCalc_Damage()
{
	RelevantAttributesToCapture.Add(DamageStatics().FireResistDef); //Add fire resist as an attribute we want to capture

	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitDamageDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitResistDef);
}

void UExecCalc_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	const UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();

	const AActor* SourceAvatar = SourceASC ? SourceASC->GetAvatarActor() : nullptr;
	const AActor* TargetAvatar = TargetASC ? TargetASC->GetAvatarActor() : nullptr;

	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	//Build the FAggregatorEvaluateParameters type for use in AttemptCalculateCapturedAttributeMagnitude - requires the source/target aggregated tags
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	FAggregatorEvaluateParameters EvaluationParamters;
	EvaluationParamters.SourceTags = SourceTags;
	EvaluationParamters.TargetTags = TargetTags;
	
	//Get damage set by caller magnitude
	float Damage = 0.f;
	for (const TTuple<FGameplayTag, FGameplayTag>& Pair : FMayhemGameplayTags::Get().DamageTypesToResistances)
	{
		const float DamageTypeValue = Spec.GetSetByCallerMagnitude(Pair.Key);
		Damage += DamageTypeValue; //By default GetSetByCallerMagnitude returns zero if it can't find a value so this should be fine to do
	}
	//float Damage = Spec.GetSetByCallerMagnitude(FMayhemGameplayTags::Get().Damage);

	//Process critical hit logic - Note refactor all this to a private function. Will get very messy with additional damage modifiers
	float SourceCriticalHitChance = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitChanceDef, EvaluationParamters, SourceCriticalHitChance);
	SourceCriticalHitChance = FMath::Max<float>(SourceCriticalHitChance, 0.f);

	float TargetCriticalHitResistance = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitResistDef, EvaluationParamters, TargetCriticalHitResistance);
	TargetCriticalHitResistance = FMath::Max<float>(TargetCriticalHitResistance, 0.f);

	float SourceCriticalHitDamage = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitDamageDef, EvaluationParamters, SourceCriticalHitDamage);
	SourceCriticalHitDamage = FMath::Max<float>(SourceCriticalHitDamage, 0.f);

	//Current logic is critical hit chance - critical hit resistance - In the future could just say the critical hit resist reduces critical hit damage
	const float EffectiveCriticalHitChance = SourceCriticalHitChance - TargetCriticalHitResistance * 0.25f;
	const bool bCriticalHit = FMath::RandRange(1, 100) < EffectiveCriticalHitChance;

	//Assign the critical hit bool in MayhemAbilityTypes Context
	FGameplayEffectContextHandle EffectContextHandle = Spec.GetContext();
	UMayhemAbilitySystemBPLibrary::SetIsCriticalHit(EffectContextHandle, bCriticalHit);

	//Apply critical hit damage if applicable
	Damage = bCriticalHit ? 2.f * Damage + SourceCriticalHitDamage : Damage;

	//After all modifications are complete add the damage value to the output execution
	const FGameplayModifierEvaluatedData EvaluatedData(UMayhemAttributeSet::GetIncomingDamageAttribute(), EGameplayModOp::Additive, Damage);
	OutExecutionOutput.AddOutputModifier(EvaluatedData);

	//float FireResist = 0.f; //Init variable used to capture actual attribute value

	//ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().FireResistDef, EvaluationParamters, FireResist);
	//NOTE: Must clamp here as this process isn't calling the pre attribute change functions
	//FireResist = FMath::Max<float>(0.f, FireResist);

	//This would modify the fire resist value if I changed FireResit variable
	//const FGameplayModifierEvaluatedData EvaluatedData(DamageStatics().FireResistProperty, EGameplayModOp::Additive, FireResist); //Note: this isn't actual changing the value but we need to satisfy the AddOutputModifer call
	//OutExecutionOutput.AddOutputModifier(EvaluatedData);
}
