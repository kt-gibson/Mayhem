// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/ExecCalc/ExecCalc_Damage.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/MayhemAttributeSet.h"
#include "MayhemGameplayTags.h"
#include "MayhemAbilityTypes.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/MayhemAbilitySystemComponent.h"

//Raw internal struct. Not exposed to reflection system (Also why F isn't at the start of the name)
struct MayhemDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(FireResist); //This uses macro magic to create an FProperty and FGameplayEffectAttributeCaptureDefinition variable
	DECLARE_ATTRIBUTE_CAPTUREDEF(ColdResist);
	DECLARE_ATTRIBUTE_CAPTUREDEF(LightningResist);
	DECLARE_ATTRIBUTE_CAPTUREDEF(PoisonResist);
	DECLARE_ATTRIBUTE_CAPTUREDEF(PhysicalResist);

	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitDamage);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitResist);
	DECLARE_ATTRIBUTE_CAPTUREDEF(SpellPenetration);

	DECLARE_ATTRIBUTE_CAPTUREDEF(IgniteChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(IgniteDamageBonus);
	DECLARE_ATTRIBUTE_CAPTUREDEF(IgniteSpreadChance);

	DECLARE_ATTRIBUTE_CAPTUREDEF(Health);
	DECLARE_ATTRIBUTE_CAPTUREDEF(MaxHealth);
	DECLARE_ATTRIBUTE_CAPTUREDEF(Chaos);
	//TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition> TagsToCaptureDefs;

	MayhemDamageStatics()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, FireResist, Target, false); //This uses macro magic to define an attribute capture def - Needs class, attribute, source/target, bool on whether to snapshot
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, ColdResist, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, LightningResist, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, PoisonResist, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, PhysicalResist, Target, false);

		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitChance, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitDamage, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, CriticalHitResist, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, SpellPenetration, Source, false);

		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, IgniteChance, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, IgniteDamageBonus, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, IgniteSpreadChance, Source, false);

		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, Health, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, MaxHealth, Target, false); //Using target to handle enemy max HP for soul harvest healing but may change to source if healing is too much
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMayhemAttributeSet, Chaos, Target, false); //Using target to handle Arcane Aegis, which is damage reduction relying on chaos of target (eg. player)

		//Map the attributes to the capture definitions - used to find the associated damage resistance to a damage type
		/*const FMayhemGameplayTags& Tags = FMayhemGameplayTags::Get();
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_FireResist, FireResistDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitChance, CriticalHitChanceDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitDamage, CriticalHitDamageDef);
		TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitResist, CriticalHitResistDef);*/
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
	RelevantAttributesToCapture.Add(DamageStatics().ColdResistDef);
	RelevantAttributesToCapture.Add(DamageStatics().LightningResistDef);
	RelevantAttributesToCapture.Add(DamageStatics().PoisonResistDef);
	RelevantAttributesToCapture.Add(DamageStatics().PhysicalResistDef);

	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitDamageDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitResistDef);
	RelevantAttributesToCapture.Add(DamageStatics().SpellPenetrationDef);

	RelevantAttributesToCapture.Add(DamageStatics().IgniteChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().IgniteDamageBonusDef);
	RelevantAttributesToCapture.Add(DamageStatics().IgniteSpreadChanceDef);

	RelevantAttributesToCapture.Add(DamageStatics().HealthDef);
	RelevantAttributesToCapture.Add(DamageStatics().MaxHealthDef);
	RelevantAttributesToCapture.Add(DamageStatics().ChaosDef);
}

void UExecCalc_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	//Stripped these from constructor and made local to Execute_Implementation
	TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition> TagsToCaptureDefs;
	const FMayhemGameplayTags& Tags = FMayhemGameplayTags::Get();
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_FireResist, DamageStatics().FireResistDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_ColdResist, DamageStatics().ColdResistDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_LightningResist, DamageStatics().LightningResistDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_PoisonResist, DamageStatics().PoisonResistDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_PhysicalResist, DamageStatics().PhysicalResistDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitChance, DamageStatics().CriticalHitChanceDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitDamage, DamageStatics().CriticalHitDamageDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_CriticalHitResist, DamageStatics().CriticalHitResistDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Secondary_SpellPenetration, DamageStatics().SpellPenetrationDef);

	TagsToCaptureDefs.Add(Tags.Attributes_Background_IgniteChance, DamageStatics().IgniteChanceDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Background_IgniteDamageBonus, DamageStatics().IgniteDamageBonusDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Background_IgniteSpreadChance, DamageStatics().IgniteSpreadChanceDef);

	TagsToCaptureDefs.Add(Tags.Attributes_Core_Health, DamageStatics().HealthDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Core_MaxHealth, DamageStatics().MaxHealthDef);
	TagsToCaptureDefs.Add(Tags.Attributes_Core_Chaos, DamageStatics().ChaosDef);

	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();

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
	FGameplayEffectContextHandle EffectContextHandle = Spec.GetContext();

	//Build the FAggregatorEvaluateParameters type for use in AttemptCalculateCapturedAttributeMagnitude - requires the source/target aggregated tags
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = SourceTags;
	EvaluationParameters.TargetTags = TargetTags;
	
	//Test for target invulnerability - currently specific to golem. Can later refactor to use a different trigger tag.
	if (TargetTags->HasTag(Tags.Damage_Immune))
	{
		FGameplayEventData EventData;
		TargetASC->HandleGameplayEvent(Tags.Abilities_Triggered_FrostShield, &EventData);
		return;
	}

	//Debuff determination
	DetermineDebuff(Spec, ExecutionParams, EvaluationParameters, TagsToCaptureDefs);

	//Get source spell penetration
	float SpellPenetration = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(TagsToCaptureDefs[Tags.Attributes_Secondary_SpellPenetration], EvaluationParameters, SpellPenetration);
	SpellPenetration = SpellPenetration / 100.f; //Convert this to decimal percentage for simple math later

	//Get background attributes for ignite damage bonus and ignite spread chance. Only process if we have fire based damage
	float IgniteDamageBonus = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(TagsToCaptureDefs[Tags.Attributes_Background_IgniteDamageBonus], EvaluationParameters, IgniteDamageBonus);

	//Get damage set by caller magnitude
	float Damage = 0.f;
	for (const TTuple<FGameplayTag, FGameplayTag>& Pair : FMayhemGameplayTags::Get().DamageTypesToResistances)
	{
		const FGameplayTag DamageTypeTag = Pair.Key;
		const FGameplayTag ResistanceTag = Pair.Value;
		checkf(TagsToCaptureDefs.Contains(ResistanceTag), TEXT("TagsToCaptureDefs doesn't contain tag: [%s] in ExecCalc_Damage"), *ResistanceTag.ToString());
		const FGameplayEffectAttributeCaptureDefinition CaptureDef = TagsToCaptureDefs[ResistanceTag]; //Note - this will crash if an unhandled resist tag is used here

		float DamageTypeValue = Spec.GetSetByCallerMagnitude(Pair.Key);
		if (DamageTypeValue <= 0.f)
			continue; //Ignore binding delegates and applying damage if it's zero

		//Test block for ignite bonus damage
		if (DamageTypeTag.MatchesTagExact(Tags.Damage_Fire) && TargetTags->HasTag(Tags.Debuff_Burn))
			ProcessIgniteDamageBonus(IgniteDamageBonus, DamageTypeValue);

		//Handle relevant resistance calculations
		float Resistance = 0.f;
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(CaptureDef, EvaluationParameters, Resistance);
		//Resistance = FMath::Clamp(Resistance, 0.f, 100.f); //Note: In the future if I want values past 100% to actually heal damage then this will have to change

		//Current spell penetration calc is to reduce resistance by percentage spell pen * resistance
		if (SpellPenetration > 0.f)
			Resistance = Resistance - (Resistance * SpellPenetration);

		//Modify DamageTypeValue
		DamageTypeValue *= (100.f - Resistance) / 100.f;

		//Check if we need to apply radial damage effect
		if (UMayhemAbilitySystemBPLibrary::IsRadialDamage(EffectContextHandle))
		{
			// 1. Override TakeDamage in MayhemCharacterBase
			// 2. Create delegate OnDamageDelegate, broadcast damage received in TakeDamage - done in MayhemCharacterBase
			// 3. Bind lambda to OnDamageDelegate on the Victim here
			// 4. Call UGameplayStatics::ApplyRadialDamageWithFalloff to cause damage (this will result in TakeDamage being called on the victim, which will then broadcast OnDamageDelegate)
			// 5. In Lambda, set DamageTypeValue to the damage received from the broadcast

			if (ICombatInterface* CombatInterface = Cast<ICombatInterface>(TargetAvatar))
			{
				CombatInterface->GetOnDamageSignature().AddLambda([&](float DamageAmount) //& captures everything by ref
				{
					DamageTypeValue = DamageAmount;
				});
			}

			float InnerDamageRadius = UMayhemAbilitySystemBPLibrary::GetRadialDamageInnerRadius(EffectContextHandle);
			const float OuterDamageRadius = UMayhemAbilitySystemBPLibrary::GetRadialDamageOuterRadius(EffectContextHandle);
			if (SourceTags->HasTag(Tags.Abilities_Passive_WitheringBlast))
			{
				if (UMayhemAbilitySystemComponent* MayhemSourceASC = Cast<UMayhemAbilitySystemComponent>(SourceASC))
				{
					FGameplayAbilitySpec* SourceSpec = MayhemSourceASC->GetSpecFromAbilityTag(Tags.Abilities_Passive_WitheringBlast);
					if (SourceSpec && SourceSpec->Ability)
					{
						const int32 AbilityLevel = FMath::Min(SourceSpec->Ability->GetAbilityLevel(), 3); //Guard to cap this at 3 and prevent weird math
						InnerDamageRadius += (OuterDamageRadius - InnerDamageRadius) * (.25f + (AbilityLevel * .25f)); //This equation basically means multiply radii delta by 50%/75%/100% and add to inner radius
					}
				}
			}

			UGameplayStatics::ApplyRadialDamageWithFalloff(
				TargetAvatar,
				DamageTypeValue,
				0.f,
				UMayhemAbilitySystemBPLibrary::GetRadialDamageOrigin(EffectContextHandle),
				//UMayhemAbilitySystemBPLibrary::GetRadialDamageInnerRadius(EffectContextHandle),
				InnerDamageRadius,
				//UMayhemAbilitySystemBPLibrary::GetRadialDamageOuterRadius(EffectContextHandle),
				OuterDamageRadius,
				1.f,
				UDamageType::StaticClass(),
				TArray<AActor*>(),
				SourceAvatar,
				nullptr);
		}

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
	SourceCriticalHitDamage = FMath::Max<float>(SourceCriticalHitDamage, 0.f) / 100.f;

	//Current logic is critical hit chance - critical hit resistance - In the future could just say the critical hit resist reduces critical hit damage
	const float EffectiveCriticalHitChance = SourceCriticalHitChance - TargetCriticalHitResistance * 0.25f;
	const bool bCriticalHit = FMath::RandRange(1, 100) < EffectiveCriticalHitChance;

	//Check if a blocked hit was detected
	if (UMayhemAbilitySystemBPLibrary::IsBlockedHit(EffectContextHandle))
	{
		//Current logic will just be half the damage when blocked
		//GEngine->AddOnScreenDebugMessage(1, 8.f, FColor::Green, FString::Printf(TEXT("BLOCKED HIT DETECTED!")));
		Damage = Damage / 2.f;
	}

	//Assign the critical hit bool in MayhemAbilityTypes Context
	UMayhemAbilitySystemBPLibrary::SetIsCriticalHit(EffectContextHandle, bCriticalHit);

	//Apply critical hit damage if applicable
	Damage = bCriticalHit ? (2.f + SourceCriticalHitDamage) * Damage : Damage;

	float TargetHealth = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(TagsToCaptureDefs[Tags.Attributes_Core_Health], EvaluationParameters, TargetHealth);
	//Handle scenario where source has Overpower perk and they are doing damage past 0
	if (SourceTags->HasTag(Tags.Abilities_Passive_Overpower))
	{
		ProcessOverpowerDetonate(Damage, TargetHealth, ExecutionParams, Tags.Abilities_Triggered_Detonate);
	}

	//Handle scenario where enemy is going to be destroyed and player has Soul Harvest Perk
	if (SourceTags->HasTag(Tags.Abilities_Passive_SoulHarvest))
	{
		float TargetMaxHealth = 0.f;
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(TagsToCaptureDefs[Tags.Attributes_Core_MaxHealth], EvaluationParameters, TargetMaxHealth);
		ProcessSoulHarvest(Damage, TargetHealth, TargetMaxHealth, ExecutionParams, SourceASC, Tags.Abilities_Passive_SoulHarvest);
	}

	//Handle scenario where player has Arcane Aegis perk and we need to reduce damage and spend chaos
	if (TargetTags->HasTag(Tags.Abilities_Passive_ArcaneAegis))
	{
		float TargetChaos = 0.f;
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(TagsToCaptureDefs[Tags.Attributes_Core_Chaos], EvaluationParameters, TargetChaos);

		if (TargetChaos > 0)
		{
			//If target has chaos we take the least of TargetChaos vs. DamageReduction amount
			if (UMayhemAbilitySystemComponent* MayhemTargetASC = Cast<UMayhemAbilitySystemComponent>(TargetASC))
			{
				FGameplayAbilitySpec* TargetSpec = MayhemTargetASC->GetSpecFromAbilityTag(Tags.Abilities_Passive_ArcaneAegis);
				if (TargetSpec && TargetSpec->Ability)
				{
					const int32 AbilityLevel = FMath::Min(TargetSpec->Ability->GetAbilityLevel(), 3); //Guard to cap this at 3 and prevent weird math
					//Rather than making a new attribute do a forced calculation. It's 5 * Ability Level + 1, maxxing at 20.f (Currently 10%, 15%, 20%)
					float DamageReduction = FMath::Min(TargetChaos, (Damage * ((5.f * (AbilityLevel + 1)) / 100))); 

					if (DamageReduction > 0.1f) //Avoiding subtracting trivial amounts due to precision error
					{
						//1. Reduce damage amount
						Damage -= DamageReduction;

						//2. Reduce chaos amount
						UGameplayEffect* GEChaosLoss = NewObject<UGameplayEffect>(GetTransientPackage(), FName(TEXT("ChaosLoss")));
						GEChaosLoss->DurationPolicy = EGameplayEffectDurationType::Instant;

						int32 Idx = GEChaosLoss->Modifiers.Num();
						GEChaosLoss->Modifiers.SetNum(Idx + 1);
						FGameplayModifierInfo& Info = GEChaosLoss->Modifiers[Idx];
						Info.ModifierMagnitude = FScalableFloat(-DamageReduction); //Subtract the final reduction amount from chaos
						Info.ModifierOp = EGameplayModOp::Additive;
						Info.Attribute = UMayhemAttributeSet::GetChaosAttribute();

						TargetASC->ApplyGameplayEffectToSelf(GEChaosLoss, 1.0f, TargetASC->MakeEffectContext());//Note - this used to be SourceASC so retest if buggy
					}
				}
			}
		}
	}

	//Handle source chaos gain
	float ChaosGain = UMayhemAbilitySystemBPLibrary::GetChaosGain(EffectContextHandle);
	if (ChaosGain > 0.f)
	{
		UGameplayEffect* GEChaosGain = NewObject<UGameplayEffect>(GetTransientPackage(), FName(TEXT("ChaosGain")));
		GEChaosGain->DurationPolicy = EGameplayEffectDurationType::Instant;

		int32 Idx = GEChaosGain->Modifiers.Num();
		GEChaosGain->Modifiers.SetNum(Idx + 1);
		FGameplayModifierInfo& Info = GEChaosGain->Modifiers[Idx];
		Info.ModifierMagnitude = FScalableFloat(ChaosGain);
		Info.ModifierOp = EGameplayModOp::Additive;
		Info.Attribute = UMayhemAttributeSet::GetChaosAttribute();

		SourceASC->ApplyGameplayEffectToSelf(GEChaosGain, 1.0f, SourceASC->MakeEffectContext());
	}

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

void UExecCalc_Damage::DetermineDebuff(const FGameplayEffectSpec& Spec, const FGameplayEffectCustomExecutionParameters& ExecutionParams, FAggregatorEvaluateParameters& EvaluationParameters, 
	const TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition>& InTagsToDefs) const
{
	const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get();

	float IgniteSpreadChance = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(InTagsToDefs[GameplayTags.Attributes_Background_IgniteSpreadChance], EvaluationParameters, IgniteSpreadChance);

	for (TTuple<FGameplayTag, FGameplayTag> Pair : GameplayTags.DamageTypesToDebuffs)
	{
		const FGameplayTag& DamageType = Pair.Key;
		const FGameplayTag& DebuffType = Pair.Value;
		const float TypeDamage = Spec.GetSetByCallerMagnitude(DamageType, false, -1.f);
		if (TypeDamage > -.5f) //.5 padding for floating point imprecision
		{
			//Determine if there was a successful debuff
			float SourceDebuffChance = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Chance, false, -1.f);

			//Get the ignite based attributes
			if (DamageType.MatchesTagExact(GameplayTags.Damage_Fire))
			{
				float IgniteChance = 0.f;
				ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(InTagsToDefs[GameplayTags.Attributes_Background_IgniteChance], EvaluationParameters, IgniteChance);
				SourceDebuffChance += IgniteChance;
			}

			//Get the resistance tag to the damage type of the debuff and calculate debuff chance
			float TargetDebuffResistance = 0.f;
			const FGameplayTag& ResistanceTag = GameplayTags.DamageTypesToResistances[DamageType];
			ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(InTagsToDefs[ResistanceTag], EvaluationParameters, TargetDebuffResistance);
			TargetDebuffResistance = FMath::Max<float>(TargetDebuffResistance, 0.f);
			//Each resistance point takes 1% chance off debuff chance
			const float EffectiveDebuffChance = SourceDebuffChance * (100 - TargetDebuffResistance) / 100.f;
			const bool bDebuff = FMath::RandRange(1, 100) < EffectiveDebuffChance;
			if (bDebuff)
			{
				//If debuff is found set the relevant debuff params (Damage type, damage, duration, frequency)
				//TODO: Make ignite a triggered gameplay ability that simply applies the damage over time effect.
				//This way it's no longer needed to go through the trouble of applying it manually and having it avoid resistances
				FGameplayEffectContextHandle ContextHandle = Spec.GetContext();
				UMayhemAbilitySystemBPLibrary::SetIsSuccessfulDebuff(ContextHandle, true);
				UMayhemAbilitySystemBPLibrary::SetDamageType(ContextHandle, DamageType);

				const float DebuffDamage = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Damage, false, -1.f);
				const float DebuffDuration = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Duration, false, -1.f);
				const float DebuffFrequency = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Frequency, false, -1.f);
				
				UMayhemAbilitySystemBPLibrary::SetDebuffDamage(ContextHandle, DebuffDamage);
				UMayhemAbilitySystemBPLibrary::SetDebuffDuration(ContextHandle, DebuffDuration);
				UMayhemAbilitySystemBPLibrary::SetDebuffFrequency(ContextHandle, DebuffFrequency);

				//Test block for spreading ignite
				ProcessIgniteSpreadChance(IgniteSpreadChance, ExecutionParams, GameplayTags);
			}
		}
	}
}

void UExecCalc_Damage::ProcessIgniteDamageBonus(const float& InDamageBonus, float& InDamage) const
{
	if (InDamageBonus >= 0.05f)
	{
		InDamage += InDamage * InDamageBonus;
	}
}

/*
	This function will check whether ignite should spread to nearby actors. Right now it will rely on creating manual GEs,
	however it's likely going to be a much better idea at a later date to refactor this to be a GE made in blueprint that is
	stored in a data asset and this exec calc is given access to. Better yet, it could be an event driven gameplay ability.
*/
void UExecCalc_Damage::ProcessIgniteSpreadChance(const float& InSpreadChance, const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	const FMayhemGameplayTags& Tags) const
{
	if (InSpreadChance > 0.5f)
	{
		AActor* OriginActor = ExecutionParams.GetTargetAbilitySystemComponent()->GetAvatarActor();
		//DrawDebugSphere(OriginActor->GetWorld(), OriginActor->GetActorLocation(), 500.f, 12, FColor::Red, false, 5.f, 0, 2.f);
		TArray<AActor*> OverlappedActors;
		TArray<AActor*> ActorsToIgnore = { ExecutionParams.GetSourceAbilitySystemComponent()->GetAvatarActor(), ExecutionParams.GetTargetAbilitySystemComponent()->GetAvatarActor() };
		UMayhemAbilitySystemBPLibrary::GetLivePlayersWithinRadius(OriginActor->GetWorld(), OverlappedActors, ActorsToIgnore,
			500.f, OriginActor->GetActorLocation());

		for (AActor* OverlappedActor : OverlappedActors)
		{
			const bool bSuccessfulSpread = FMath::RandRange(0, 100) <= InSpreadChance;
			const bool bHasDebuff = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OverlappedActor)->HasMatchingGameplayTag(Tags.Debuff_Burn);

			if (bSuccessfulSpread && !bHasDebuff)
			{
				FGameplayEventData EventData;
				EventData.Instigator = ExecutionParams.GetSourceAbilitySystemComponent()->GetAvatarActor();
				EventData.Target = OverlappedActor;
				EventData.EventMagnitude = 5.f; //Hard code for now but this should be calculated
				ExecutionParams.GetSourceAbilitySystemComponent()->HandleGameplayEvent(Tags.Abilities_Triggered_IgniteSpread, &EventData);
			}
		}
	}
}

void UExecCalc_Damage::ProcessOverpowerDetonate(const float& InDamage, const float& InTargetHealth,
	const FGameplayEffectCustomExecutionParameters& ExecutionParams, const FGameplayTag& Tag) const
{
	//Detonate only allowed if damage goes past zero
	if (InTargetHealth - InDamage < 0.f)
	{
		const int32 Roll = FMath::RandRange(0, 100);
		//if (Roll <= 25) //25% chance to detonate - Later todo will be adding modifiers to this
		//{
			AActor* SourceActor = ExecutionParams.GetSourceAbilitySystemComponent()->GetAvatarActor();
			AActor* TargetActor = ExecutionParams.GetTargetAbilitySystemComponent()->GetAvatarActor();
			FGameplayEventData EventData;
			EventData.Instigator = SourceActor;
			EventData.Target = TargetActor;
			EventData.EventMagnitude = FMath::Abs(InTargetHealth - InDamage); //Currently just remainder damage
			//const FGameplayEventData ConstEventData = FGameplayEventData(EventData); //Have to copy as const for use with HandleGameplayEvent
			ExecutionParams.GetSourceAbilitySystemComponent()->HandleGameplayEvent(Tag, &EventData);
		//}
	}
}

void UExecCalc_Damage::ProcessSoulHarvest(const float& InDamage, const float& InTargetHealth, const float& InTargetMaxHealth,
	const FGameplayEffectCustomExecutionParameters& ExecutionParams, UAbilitySystemComponent* ASC, const FGameplayTag& AbilityTag) const
{
	//If we know that the target is about to get killed just add their max hp to source
	if (InTargetHealth - InDamage < 0.f)
	{
		if (UMayhemAbilitySystemComponent* MayhemTargetASC = Cast<UMayhemAbilitySystemComponent>(ASC))
		{
			FGameplayAbilitySpec* TargetSpec = MayhemTargetASC->GetSpecFromAbilityTag(AbilityTag);
			if (TargetSpec && TargetSpec->Ability)
			{
				UGameplayEffect* GEHealthGain = NewObject<UGameplayEffect>(GetTransientPackage(), FName(TEXT("HealthGain")));
				GEHealthGain->DurationPolicy = EGameplayEffectDurationType::Instant;

				//Heal amount is intended to be 3%/4%/5% of enemy max HP. May later refactor to be some percentage of player HP instead as enemies might end up with huge health numbers
				const int32 AbilityLevel = FMath::Min(TargetSpec->Ability->GetAbilityLevel(), 3); //Guard to cap this at 3 and prevent weird math
				const float HealAmount = InTargetMaxHealth * ((3.f + (AbilityLevel - 1)) / 100);

				int32 Idx = GEHealthGain->Modifiers.Num();
				GEHealthGain->Modifiers.SetNum(Idx + 1);
				FGameplayModifierInfo& Info = GEHealthGain->Modifiers[Idx];
				Info.ModifierMagnitude = FScalableFloat(HealAmount);
				Info.ModifierOp = EGameplayModOp::Additive;
				Info.Attribute = UMayhemAttributeSet::GetHealthAttribute();

				ASC->ApplyGameplayEffectToSelf(GEHealthGain, 1.0f, ASC->MakeEffectContext());
			}
		}
	}
}
