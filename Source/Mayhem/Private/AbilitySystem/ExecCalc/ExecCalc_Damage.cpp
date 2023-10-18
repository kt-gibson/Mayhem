// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/ExecCalc/ExecCalc_Damage.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "MayhemGameplayTags.h"
#include "MayhemAbilityTypes.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Interaction/CombatInterface.h"

//Raw internal struct. Not exposed to reflection system (Also why F isn't at the start of the name)
struct MayhemDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(FireResist); //This uses macro magic to create an FProperty and FGameplayEffectAttributeCaptureDefinition variable

	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitDamage);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitResist);

	TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition> TagsToCaptureDefs;

	MayhemDamageStatics()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, FireResist, Target, false); //This uses macro magic to define an attribute capture def - Needs class, attribute, source/target, bool on whether to snapshot

		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitChance, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitDamage, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitResist, Target, false);

		//Map the attributes to the capture definitions - used to find the associated damage resistance to a damage type
		const FMayhemGameplayTags& Tags = FMayhemGameplayTags::Get();
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_FireResist, FireResistDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitChance, CriticalHitChanceDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitDamage, CriticalHitDamageDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitResist, CriticalHitResistDef);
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

	AActor* SourceAvatar = SourceASC ? SourceASC->GetAvatarActor() : nullptr;
	AActor* TargetAvatar = TargetASC ? TargetASC->GetAvatarActor() : nullptr;

	int32 SourcePlayerLevel = 1;
	if (SourceAvatar->Implements<UCombatInterface>())
	{
		SourcePlayerLevel = ICombatInterface::Execute_GetPlayerLevel(SourceAvatar);
	}
	int32 TargetPlayerLevel = 1;
	if (TargetAvatar->Implements<UCombatInterface>())
	{
		TargetPlayerLevel = ICombatInterface::Execute_GetPlayerLevel(TargetAvatar);
	}

	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	//Build the FAggregatorEvaluateParameters type for use in AttemptCalculateCapturedAttributeMagnitude - requires the source/target aggregated tags
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = SourceTags;
	EvaluationParameters.TargetTags = TargetTags;
	
	//Get damage set by caller magnitude
	float Damage = 0.f;
	for (const TTuple<FGameplayTag, FGameplayTag>& Pair : FMayhemGameplayTags::Get().DamageTypesToResistances)
	{
		const FGameplayTag DamageTypeTag = Pair.Key;
		const FGameplayTag ResistanceTag = Pair.Value;
		checkf(MayhemDamageStatics().TagsToCaptureDefs.Contains(ResistanceTag), TEXT("TagsToCaptureDefs doesn't contain tag: [%s] in ExecCalc_Damage"), *ResistanceTag.ToString());
		const FGameplayEffectAttributeCaptureDefinition CaptureDef = MayhemDamageStatics().TagsToCaptureDefs[ResistanceTag]; //Note - this will crash if an unhandled resist tag is used here

		float DamageTypeValue = Spec.GetSetByCallerMagnitude(Pair.Key);

		//Handle relevant resistance calculations
		float Resistance = 0.f;
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(CaptureDef, EvaluationParameters, Resistance);
		Resistance = FMath::Clamp(Resistance, 0.f, 100.f); //Note: In the future if I want values past 100% to actually heal damage then this will have to change

		//Modify DamageTypeValue
		DamageTypeValue *= (100.f - Resistance) / 100.f;

		Damage += DamageTypeValue; //By default GetSetByCallerMagnitude returns zero if it can't find a value so this should be fine to do
	}
	//float Damage = Spec.GetSetByCallerMagnitude(FMayhemGameplayTags::Get().Damage);

	//Process critical hit logic - Note refactor all this to a private function. Will get very messy with additional damage modifiers
	float SourceCriticalHitChance = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitChanceDef, EvaluationParameters, SourceCriticalHitChance);
	SourceCriticalHitChance = FMath::Max<float>(SourceCriticalHitChance, 0.f);

	float TargetCriticalHitResistance = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitResistDef, EvaluationParameters, TargetCriticalHitResistance);
	TargetCriticalHitResistance = FMath::Max<float>(TargetCriticalHitResistance, 0.f);

	float SourceCriticalHitDamage = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitDamageDef, EvaluationParameters, SourceCriticalHitDamage);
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

	//ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().FireResistDef, EvaluationParameters, FireResist);
	//NOTE: Must clamp here as this process isn't calling the pre attribute change functions
	//FireResist = FMath::Max<float>(0.f, FireResist);

	//This would modify the fire resist value if I changed FireResit variable
	//const FGameplayModifierEvaluatedData EvaluatedData(DamageStatics().FireResistProperty, EGameplayModOp::Additive, FireResist); //Note: this isn't actual changing the value but we need to satisfy the AddOutputModifer call
	//OutExecutionOutput.AddOutputModifier(EvaluatedData);
}
