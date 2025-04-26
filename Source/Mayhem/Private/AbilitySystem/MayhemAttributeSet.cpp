// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MayhemAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "GameFramework/Character.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "MayhemGameplayTags.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Player/MayhemPlayerController.h"
#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Mayhem/MayhemLogChannels.h"
#include "Interaction/PlayerInterface.h"
#include "MayhemAbilityTypes.h"

UMayhemAttributeSet::UMayhemAttributeSet()
{
	//InitHealth(100.f); //Derived from ability system macro - note: these are normally changed via gameplay effects
	//InitMaxHealth(100.f);
	//InitChaos(0.f);
	//InitMaxChaos(100.f);
	const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get(); //Get the static reference to GameplayTags singleton

	//Map tags to their respective getter functions. Tags to attributes is defined as a key / value pair where the value is a delegate function pointer
	//Map resistance tags
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_FireResist, GetFireResistAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_ColdResist, GetColdResistAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_LightningResist, GetLightningResistAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_PoisonResist, GetPoisonResistAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_PhysicalResist, GetPhysicalResistAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_CriticalHitResist, GetCriticalHitResistAttribute);

	//Map damage tags
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_CriticalHitChance, GetCriticalHitChanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_CriticalHitDamage, GetCriticalHitDamageAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_SpellPenetration, GetSpellPenetrationAttribute);

	//Map background attribute tags
	TagsToAttributes.Add(GameplayTags.Attributes_Background_IgniteChance, GetIgniteChanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Background_IgniteDamageBonus, GetIgniteDamageBonusAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Background_IgniteSpreadChance, GetIgniteSpreadChanceAttribute);
}

//This function registers variables for replication
void UMayhemAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	//Core attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, Health, COND_None, REPNOTIFY_Always); // This registers health as replicated. No conditions applied. ALWAYS replicated (can use on changed option if optimzing)
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, Chaos, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, MaxChaos, COND_None, REPNOTIFY_Always);

	//Resistance attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, FireResist, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, ColdResist, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, LightningResist, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, PoisonResist, COND_None, REPNOTIFY_Always);

	//Damage modifying attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, CriticalHitChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, CriticalHitDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, CriticalHitResist, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, SpellPenetration, COND_None, REPNOTIFY_Always);

	//Background attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, IgniteChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, IgniteDamageBonus, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMayhemAttributeSet, IgniteSpreadChance, COND_None, REPNOTIFY_Always);
}

//This is triggered before an attribute change - this function is basically only used for clamping values
void UMayhemAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	if (Attribute == GetChaosAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxChaos());
	}
	if (Attribute == GetMaxHealthAttribute())
	{
		if (GetHealth() > NewValue)
		{
			SetHealth(FMath::Clamp(GetHealth(), 0.f, NewValue));
		}
	}
}
//This function is used for clamping attributes as they can go past max values after PreAttributeChange is called
void UMayhemAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	FEffectProperties Props;
	SetEffectProperties(Data, Props);

	//Exit early if the enemy is dead
	if (Props.TargetCharacter->Implements<UCombatInterface>() && ICombatInterface::Execute_IsDead(Props.TargetCharacter)) return;

	//TODO: When max health / max chaos change need to recalculate here
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth())); //Need to clamp here as well because values can be recalculated after preattributechange runs
		//UE_LOG(LogTemp, Warning, TEXT("Changed Health on %s, Health: %f"), *Props.TargetAvatarActor->GetName(), GetHealth());
	}
	if (Data.EvaluatedData.Attribute == GetChaosAttribute())
	{
		SetChaos(FMath::Clamp(GetChaos(), 0.f, GetMaxChaos()));
	}
	if (Data.EvaluatedData.Attribute == GetMaxHealthAttribute())
	{
		if (GetHealth() > GetMaxHealth())
		{
			SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));
		}
	}
	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		HandleIncomingDamage(Props);
	}

	if (Data.EvaluatedData.Attribute == GetIncomingXPAttribute())
	{
		HandleIncomingXP(Props);
	}
}

void UMayhemAttributeSet::HandleIncomingDamage(const FEffectProperties& Props)
{
	const float LocalIncomingDamage = GetIncomingDamage();
	SetIncomingDamage(0.f); //Reset the Incoming Damage Meta Attribute after consuming it
	if (LocalIncomingDamage > 0.f)
	{
		const float NewHealth = GetHealth() - LocalIncomingDamage;
		SetHealth(FMath::Clamp(NewHealth, 0.f, GetMaxHealth()));
		const bool bFatal = NewHealth <= 0.f; //Simple check to see if incoming damage was fatal

		if (bFatal)
		{
			ICombatInterface* CombatInterface = Cast<ICombatInterface>(Props.TargetAvatarActor);
			if (CombatInterface)
			{
				CombatInterface->Die(UMayhemAbilitySystemBPLibrary::GetDeathImpulse(Props.EffectContextHandle));
			}
			SendXPEvent(Props);
		}
		else
		{
			FGameplayTagContainer TagContainer;
			TagContainer.AddTag(FMayhemGameplayTags::Get().Effects_HitReact);
			Props.TargetASC->TryActivateAbilitiesByTag(TagContainer);

			const FVector& KnockbackForce = UMayhemAbilitySystemBPLibrary::GetKnockbackForce(Props.EffectContextHandle);
			if (!KnockbackForce.IsNearlyZero(1.f))
			{
				Props.TargetCharacter->LaunchCharacter(KnockbackForce, true, true);
			}
		}

		//Add resource if this player has the relevant passive - for now just see if it's possible to set the source resource gen
		/*if (Props.SourceAvatarActor->Implements<UPlayerInterface>())
		{
			if (UMayhemAttributeSet* AS = const_cast<UMayhemAttributeSet*>(Cast<UMayhemAttributeSet>(Props.SourceASC->GetAttributeSet(this->GetClass()))))
			{
				//Just add some chaos
				const float NewChaos = AS->GetChaos() + 15.f;
				AS->SetChaos(FMath::Clamp(NewChaos, 0.f, AS->GetMaxChaos()));
			}
		}*/

		//Show the damage text - Ignore self damage
		const bool bCriticalHit = UMayhemAbilitySystemBPLibrary::IsCriticalHit(Props.EffectContextHandle);
		ShowFloatingText(Props, LocalIncomingDamage, bCriticalHit);
		//Check for debuffs
		if (UMayhemAbilitySystemBPLibrary::IsSuccessfulDebuff(Props.EffectContextHandle))
		{
			//Handle Debuff
			Debuff(Props);
		}
	}
}

void UMayhemAttributeSet::HandleIncomingXP(const FEffectProperties& Props)
{
	const float LocalIncomingXP = GetIncomingXP();
	SetIncomingXP(0.f);

	//Source character is the owner, since GA_ListenForEvents applies GE_EventBasedEffect, adding to Incoming XP
	if (Props.SourceCharacter->Implements<UPlayerInterface>() && Props.SourceCharacter->Implements<UCombatInterface>()) //Extra safety just in case. AI won't implement player interface
	{
		const int32 CurrentLevel = ICombatInterface::Execute_GetPlayerLevel(Props.SourceCharacter);
		const int32 CurrentXP = IPlayerInterface::Execute_GetXP(Props.SourceCharacter);
		const int32 NewLevel = IPlayerInterface::Execute_FindLevelForXP(Props.SourceCharacter, CurrentXP + LocalIncomingXP);
		const int32 NumLevelUps = NewLevel - CurrentLevel;

		//If num level ups is greater than zero then at least one level up has occurred
		if (NumLevelUps > 0)
		{
			//Process the level up by getting the spell points that should be awarded, adding to the available spell point pool, and executing the level up
			const int32 SpellPointsReward = IPlayerInterface::Execute_GetSpellPointsReward(Props.SourceCharacter, CurrentLevel);
			IPlayerInterface::Execute_AddToPlayerLevel(Props.SourceCharacter, NumLevelUps);
			//NOTE: Since the DA for level up info awards 1 point per level, doing a simple 1 * NumLevelOfLevelUps to handle multi level up scenario
			IPlayerInterface::Execute_AddToSpellPoints(Props.SourceCharacter, SpellPointsReward * NumLevelUps);
			IPlayerInterface::Execute_LevelUp(Props.SourceCharacter);
		}

		IPlayerInterface::Execute_AddToXP(Props.SourceCharacter, LocalIncomingXP);
	}
}

//This function will create a custom gameplay effect through c++ and apply it
void UMayhemAttributeSet::Debuff(const FEffectProperties& Props)
{
	const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get();
	FGameplayEffectContextHandle EffectContext = Props.SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(Props.SourceAvatarActor);

	const FGameplayTag DamageType = UMayhemAbilitySystemBPLibrary::GetDamageType(Props.EffectContextHandle);
	const float DebuffDamage = UMayhemAbilitySystemBPLibrary::GetDebuffDamage(Props.EffectContextHandle);
	const float DebuffDuration = UMayhemAbilitySystemBPLibrary::GetDebuffDuration(Props.EffectContextHandle);
	const float DebuffFrequency = UMayhemAbilitySystemBPLibrary::GetDebuffFrequency(Props.EffectContextHandle);

	FString DebuffName = FString::Printf(TEXT("DynamicDebuff_%s"), *DamageType.ToString());
	UGameplayEffect* Effect = NewObject<UGameplayEffect>(GetTransientPackage(), FName(DebuffName));

	Effect->DurationPolicy = EGameplayEffectDurationType::HasDuration;
	Effect->Period = DebuffFrequency;
	Effect->DurationMagnitude = FScalableFloat(DebuffDuration);

	/** These tags are applied to the actor I am applied to */
	//UE_DEPRECATED(5.3, "Inheritable Owned Tags Container is deprecated. To configure, add a UTargetTagsGameplayEffectComponent. To access, use GetGrantedTags.")
	//Effect->InheritableOwnedTagsContainer.AddTag(GameplayTags.DamageTypesToDebuffs[DamageType]);//Apply the relevant debuff tag mapped to damage type to GE
	Effect->CachedGrantedTags.AddTag(GameplayTags.DamageTypesToDebuffs[DamageType]); //Hacky work around to Effect->InheritableOwnedTagsContainer not working with 5.4

	Effect->StackingType = EGameplayEffectStackingType::AggregateBySource;
	Effect->StackLimitCount = 1;

	const int32 Index = Effect->Modifiers.Num(); //Get the index prior to inserting so that it will become in range after the .Add()
	Effect->Modifiers.Add(FGameplayModifierInfo());
	FGameplayModifierInfo& ModifierInfo = Effect->Modifiers[Index]; //Using a ref variable to modify the Modifiers array

	//Map the damage magnitude, modifier operation, and attribute to be modified.
	ModifierInfo.ModifierMagnitude = FScalableFloat(DebuffDamage);
	ModifierInfo.ModifierOp = EGameplayModOp::Additive;
	ModifierInfo.Attribute = UMayhemAttributeSet::GetIncomingDamageAttribute();

	//Set damage type on the effect context
	if (FGameplayEffectSpec* MutableSpec = new FGameplayEffectSpec(Effect, EffectContext, 1.f))//Could implement levels at some point for debuffs in this fashion
	{
		FMayhemGameplayEffectContext* MayhemContext = static_cast<FMayhemGameplayEffectContext*>(MutableSpec->GetContext().Get());
		TSharedPtr<FGameplayTag> DebuffDamageType = MakeShareable(new FGameplayTag(DamageType));
		MayhemContext->SetDamageType(DebuffDamageType);

		Props.TargetASC->ApplyGameplayEffectSpecToSelf(*MutableSpec); //Apply the built spec to self
	}
}

void UMayhemAttributeSet::ShowFloatingText(const FEffectProperties& Props, float Damage, bool bCriticalHit) const
{
	if (Props.SourceCharacter != Props.TargetCharacter)
	{
		if (AMayhemPlayerController* PC = Cast<AMayhemPlayerController>(UGameplayStatics::GetPlayerController(Props.SourceCharacter, 0)))
		{
			PC->ShowDamageNumber(Damage, Props.TargetCharacter, bCriticalHit);
		}
	}
}

void UMayhemAttributeSet::SendXPEvent(const FEffectProperties& Props)
{
	if (Props.TargetCharacter->Implements<UCombatInterface>())
	{
		const int32 TargetLevel = ICombatInterface::Execute_GetPlayerLevel(Props.TargetCharacter);
		const ECharacterClass TargetClass = ICombatInterface::Execute_GetCharacterClass(Props.TargetCharacter); // GetCharacterClass is a blueprint native event - need the execute_
		int32 XPReward = UMayhemAbilitySystemBPLibrary::GetXPRewardForClassAndLevel(TargetClass, TargetLevel, Props.TargetCharacter);

		//If Source Character implements the player interface then shave off a portion of XPReward (for now 20%) and send that to player interface function that will give spell xp
		if (Props.SourceCharacter->Implements<UPlayerInterface>())
		{
			const int32 SpellXPReward = XPReward * 0.2f;
			XPReward -= SpellXPReward;

			//Call player interface function here
			IPlayerInterface::Execute_AddToSpellXP(Props.SourceCharacter, SpellXPReward);
		}

		const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get();
		FGameplayEventData Payload;
		Payload.EventTag = GameplayTags.Attributes_Meta_IncomingXP;
		Payload.EventMagnitude = XPReward; // Could create another Meta attribute for spell xp and broadcast that as well
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Props.SourceCharacter, GameplayTags.Attributes_Meta_IncomingXP, Payload);
	}
}

//Currently this function is used to set Props with relevant info (Basically data packaging) but is not used outside of this class
void UMayhemAttributeSet::SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& Props) const
{
	//Source = causer of the effect, Target = target of the effect (owner of this attribute set)

	Props.EffectContextHandle = Data.EffectSpec.GetContext();
	Props.SourceASC = Props.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();

	if (IsValid(Props.SourceASC) && Props.SourceASC->AbilityActorInfo.IsValid() && Props.SourceASC->AbilityActorInfo->AvatarActor.IsValid())
	{
		Props.SourceAvatarActor = Props.SourceASC->AbilityActorInfo->AvatarActor.Get();
		Props.SourceController = Props.SourceASC->AbilityActorInfo->PlayerController.Get();
		if (Props.SourceController == nullptr && Props.SourceAvatarActor != nullptr)
		{
			if (const APawn* Pawn = Cast<APawn>(Props.SourceAvatarActor))
			{
				Props.SourceController = Pawn->GetController();
			}
		}
		if (Props.SourceController)
		{
			Props.SourceCharacter = Cast<ACharacter>(Props.SourceController->GetPawn());
		}
	}

	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		Props.TargetAvatarActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		Props.TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();
		Props.TargetCharacter = Cast<ACharacter>(Props.TargetAvatarActor);
		Props.TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Props.TargetAvatarActor);
	}
}

void UMayhemAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, Health, OldHealth); //It is necessary to use this macro. It informs GAS about the incoming change to health
}

void UMayhemAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, MaxHealth, OldMaxHealth);
}

void UMayhemAttributeSet::OnRep_Chaos(const FGameplayAttributeData& OldChaos) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, Chaos, OldChaos);
}

void UMayhemAttributeSet::OnRep_MaxChaos(const FGameplayAttributeData& OldMaxChaos) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, MaxChaos, OldMaxChaos);
}

void UMayhemAttributeSet::OnRep_FireResist(const FGameplayAttributeData& OldFireResist) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, FireResist, OldFireResist);
}

void UMayhemAttributeSet::OnRep_ColdResist(const FGameplayAttributeData& OldColdResist) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, ColdResist, OldColdResist);
}

void UMayhemAttributeSet::OnRep_LightningResist(const FGameplayAttributeData& OldLightningResist) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, LightningResist, OldLightningResist);
}

void UMayhemAttributeSet::OnRep_PoisonResist(const FGameplayAttributeData& OldPoisonResist) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, PoisonResist, OldPoisonResist);
}

void UMayhemAttributeSet::OnRep_PhysicalResist(const FGameplayAttributeData& OldPhysicalResist) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, PhysicalResist, OldPhysicalResist);
}

void UMayhemAttributeSet::OnRep_CriticalHitChance(const FGameplayAttributeData& OldCriticalHitChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, CriticalHitChance, OldCriticalHitChance);
}

void UMayhemAttributeSet::OnRep_CriticalHitDamage(const FGameplayAttributeData& OldCriticalHitDamage) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, CriticalHitDamage, OldCriticalHitDamage);
}

void UMayhemAttributeSet::OnRep_CriticalHitResist(const FGameplayAttributeData& OldCriticalHitResist) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, CriticalHitResist, OldCriticalHitResist);
}

void UMayhemAttributeSet::OnRep_SpellPenetration(const FGameplayAttributeData& OldSpellPenetration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, SpellPenetration, OldSpellPenetration);
}

void UMayhemAttributeSet::OnRep_IgniteChance(const FGameplayAttributeData& OldIgniteChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, IgniteChance, OldIgniteChance);
}

void UMayhemAttributeSet::OnRep_IgniteDamageBonus(const FGameplayAttributeData& OldIgniteDamage) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, IgniteDamageBonus, OldIgniteDamage);
}

void UMayhemAttributeSet::OnRep_IgniteSpreadChance(const FGameplayAttributeData& OldIgniteSpreadChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMayhemAttributeSet, IgniteSpreadChance, OldIgniteSpreadChance);
}
