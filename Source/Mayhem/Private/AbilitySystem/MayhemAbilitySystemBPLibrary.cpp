// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Mayhem/MayhemGameModeBase.h"
#include "Player/MayhemPlayerState.h"
#include "UI/WidgetController/MayhemWidgetController.h"
#include "MayhemAbilityTypes.h"
#include "Interaction/CombatInterface.h"
#include "UI/HUD/MayhemHUD.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "MayhemGameplayTags.h"
#include "Game/LoadScreenSaveGame.h"
#include "Engine/OverlapResult.h"
#include "Actor/MayhemProjectile.h"

bool UMayhemAbilitySystemBPLibrary::MakeWidgetControllerParams(const UObject* WorldContextObject, FWidgetControllerParams& OutWCParams, AMayhemHUD*& OutMayhemHUD)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0))
	{
		OutMayhemHUD = Cast<AMayhemHUD>(PC->GetHUD());
		if (OutMayhemHUD)
		{
			AMayhemPlayerState* PS = PC->GetPlayerState<AMayhemPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			OutWCParams.AttributeSet = AS;
			OutWCParams.AbilitySystemComponent = ASC;
			OutWCParams.PlayerState = PS;
			return true;
		}
	}
	return false; //Was unable to retrieve the widget controller
}

//This function gets the Overlay widget controller. This will allow for hookup to the attribute set
UOverlayWidgetController* UMayhemAbilitySystemBPLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AMayhemHUD* MayhemHUD = nullptr;
	if (MakeWidgetControllerParams(WorldContextObject, WCParams, MayhemHUD))
	{
		return MayhemHUD->GetOverlayWidgetController(WCParams);
	}

	return nullptr; //Was unable to retrieve the widget controller, just return nullptr
}

UAttributeMenuWidgetController* UMayhemAbilitySystemBPLibrary::GetAttributeMenuWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AMayhemHUD* MayhemHUD = nullptr;
	if (MakeWidgetControllerParams(WorldContextObject, WCParams, MayhemHUD))
	{
		return MayhemHUD->GetAttributeMenuWidgetController(WCParams);
	}

	return nullptr;
}

USpellMenuWidgetController* UMayhemAbilitySystemBPLibrary::GetSpellMenuWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AMayhemHUD* MayhemHUD = nullptr;
	if (MakeWidgetControllerParams(WorldContextObject, WCParams, MayhemHUD))
	{
		return MayhemHUD->GetSpellMenuWidgetController(WCParams);
	}

	return nullptr;
}

ULootMenuWidgetController* UMayhemAbilitySystemBPLibrary::GetLootMenuWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AMayhemHUD* MayhemHUD = nullptr;
	if (MakeWidgetControllerParams(WorldContextObject, WCParams, MayhemHUD))
	{
		return MayhemHUD->GetLootMenuWidgetController(WCParams);
	}

	return nullptr;
}

ULevelSelectWidgetController* UMayhemAbilitySystemBPLibrary::GetLevelSelectWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AMayhemHUD* MayhemHUD = nullptr;
	if (MakeWidgetControllerParams(WorldContextObject, WCParams, MayhemHUD))
	{
		return MayhemHUD->GetLevelSelectWidgetController(WCParams);
	}

	return nullptr;
}

//This function will initialize default attributes (health, etc) to an actor
void UMayhemAbilitySystemBPLibrary::InitializeDefaultAttributes(const UObject* WorldContextObject, ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC)
{
	AMayhemGameModeBase* MayhemGM = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (MayhemGM == nullptr) return;

	FCharacterClassDefaultInfo ClassDefaultInfo = MayhemGM->CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	
	const FGameplayEffectSpecHandle CoreAttributesSpecHandle = ASC->MakeOutgoingSpec(ClassDefaultInfo.CoreAttributes, Level, ASC->MakeEffectContext());
	ASC->ApplyGameplayEffectSpecToSelf(*CoreAttributesSpecHandle.Data.Get());
	
	//TODO: Apply any relevant secondary or other attributes if they are later implemented
}

void UMayhemAbilitySystemBPLibrary::InitializeDefaultAttributesFromSaveData(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, ULoadScreenSaveGame* SaveGame)
{
	UCharacterClassInfo* CharacterClassInfo = GetCharacterClassInfo(WorldContextObject);
	if (CharacterClassInfo == nullptr) return;

	const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get();

	const AActor* SourceAvatarActor = ASC->GetAvatarActor(); //Used to apply source actor object to effect context handle being built

	//Build the effect context handle for use in make outgoing spec. This is needed to apply the sepc to self
	FGameplayEffectContextHandle EffectContextHandle = ASC->MakeEffectContext();
	EffectContextHandle.AddSourceObject(SourceAvatarActor);

	//Assign the relevant attributes using the SetByCaller gameplay effect. This effect is created with a set by caller magnitude setting and uses the core attribute tags
	const FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(CharacterClassInfo->CoreAttributes_SetByCaller, 1.f, EffectContextHandle);

	//Assign set by caller magnitudes - these are carried along with the spec
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Attributes_Core_MaxHealth, SaveGame->MaxHealth);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Attributes_Core_MaxChaos, SaveGame->MaxChaos);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Attributes_Core_Health, SaveGame->Health);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Attributes_Core_Chaos, SaveGame->Chaos);

	//Potential TODO: Load in other attributes (resistances, spell pen, etc)

	//Apply the gameplay spec to self, this completes loading data
	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
}

void UMayhemAbilitySystemBPLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, ECharacterClass CharacterClass)
{
	//AMayhemGameModeBase* MayhemGM = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	//if (MayhemGM == nullptr) return;

	//Give common abilities
	UCharacterClassInfo* CharacterClassInfo = GetCharacterClassInfo(WorldContextObject); //MayhemGM->CharacterClassInfo;
	if (CharacterClassInfo == nullptr) return;

	for (TSubclassOf<UGameplayAbility> AbilityClass : CharacterClassInfo->CommonAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		ASC->GiveAbility(AbilitySpec);
	}

	//Give startup abilities
	const FCharacterClassDefaultInfo& DefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	for (TSubclassOf<UGameplayAbility> AbilityClass : DefaultInfo.StartupAbilities)
	{
		if (ASC->GetAvatarActor()->Implements<UCombatInterface>())
		{
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, ICombatInterface::Execute_GetPlayerLevel(ASC->GetAvatarActor())); //Note: Should use Execute_GetPlayer here. Currently breaks so letting it default to 1
			ASC->GiveAbility(AbilitySpec);
		}
	}
}

UCharacterClassInfo* UMayhemAbilitySystemBPLibrary::GetCharacterClassInfo(const UObject* WorldContextObject)
{
	const AMayhemGameModeBase* MayhemGameMode = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (MayhemGameMode == nullptr) return nullptr;
	return MayhemGameMode->CharacterClassInfo;
}

UAbilityInfo* UMayhemAbilitySystemBPLibrary::GetAbilityInfo(const UObject* WorldContextObject)
{
	const AMayhemGameModeBase* MayhemGameMode = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (MayhemGameMode == nullptr) return nullptr;
	return MayhemGameMode->AbilityInfo;
}

int32 UMayhemAbilitySystemBPLibrary::GetXPRewardForClassAndLevel(ECharacterClass CharacterClass, int32 CharacterLevel, const UObject* WorldContextObject)
{
	UCharacterClassInfo* CharacterClassInfo = GetCharacterClassInfo(WorldContextObject);
	if (CharacterClassInfo == nullptr) return 0;

	const FCharacterClassDefaultInfo& Info = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	const float XPReward = Info.XPReward.GetValueAtLevel(CharacterLevel);

	return static_cast<int32>(XPReward);
}

void UMayhemAbilitySystemBPLibrary::ApplyGameplayEffect(const AActor* AvatarActor, TSubclassOf<UGameplayEffect> EffectToApply, UAbilitySystemComponent* ASC, const FGameplayTag& TagToApply, float Magnitude)
{
	if (AvatarActor == nullptr || ASC == nullptr) return;

	//Build the effect context handle for use in make outgoing spec. This is needed to apply the spec to self
	FGameplayEffectContextHandle EffectContextHandle = ASC->MakeEffectContext();
	EffectContextHandle.AddSourceObject(AvatarActor);

	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(EffectToApply, 1.f, EffectContextHandle);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, TagToApply, Magnitude);

	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
}

void UMayhemAbilitySystemBPLibrary::SpawnProjectile(const FVector& SpawnLocation, const FDamageEffectParams& DamageEffectParams, const TSubclassOf<AMayhemProjectile> ProjectileClass, bool bRandomizeTarget)
{
	const FVector TargetLocation = DamageEffectParams.TargetAbilitySystemComponent->GetAvatarActor()->GetActorLocation();

	FRotator Rotation;
	if (bRandomizeTarget)
	{
		const float RandY = FMath::RandRange(-300.f, 300.f); //3 Meters left and right of target
		FVector RandomizedTargetLocation = FVector(TargetLocation.X, TargetLocation.Y + RandY, TargetLocation.Z);
		Rotation = (RandomizedTargetLocation - SpawnLocation).Rotation();
	}
	else
		Rotation = (TargetLocation - SpawnLocation).Rotation();

	FTransform SpawnTransform;
	SpawnTransform.SetLocation(SpawnLocation);
	SpawnTransform.SetRotation(Rotation.Quaternion()); //Set the spawn transform rotation

	AMayhemProjectile* Projectile = DamageEffectParams.SourceAbilitySystemComponent->GetAvatarActor()->GetWorld()->SpawnActorDeferred<AMayhemProjectile>(ProjectileClass,
		SpawnTransform,
		DamageEffectParams.SourceAbilitySystemComponent->GetAvatarActor(),
		Cast<APawn>(DamageEffectParams.SourceAbilitySystemComponent->GetAvatarActor()),
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn); //Spawn deferred is super useful when needing to apply attributes (eg. gameplay effects) before actually spawning the actor

	Projectile->DamageEffectParams = DamageEffectParams;

	Projectile->FinishSpawning(SpawnTransform);
}

//This function takes a gameplay effect context handle and casts to Mayhem Effect Context so that it can call the getter to see if a hit was critical
bool UMayhemAbilitySystemBPLibrary::IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->IsCriticalHit();
	}
	return false;
}

bool UMayhemAbilitySystemBPLibrary::IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->IsBlockedHit();
	}
	return false;
}

void UMayhemAbilitySystemBPLibrary::SetIsBlockedHit(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetIsBlockedHit(bInIsBlockedHit);
	}
}

bool UMayhemAbilitySystemBPLibrary::IsSuccessfulDebuff(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->IsSuccessfulDebuff();
	}
	return false;
}

void UMayhemAbilitySystemBPLibrary::SetIsSuccessfulDebuff(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, bool bInSuccessfulDebuff)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetIsSuccessfulDebuff(bInSuccessfulDebuff);
	}
}

float UMayhemAbilitySystemBPLibrary::GetDebuffDamage(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetDebuffDamage();
	}
	return 0.f;
}

void UMayhemAbilitySystemBPLibrary::SetDebuffDamage(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, float InDamage)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetDebuffDamage(InDamage);
	}
}

float UMayhemAbilitySystemBPLibrary::GetDebuffDuration(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetDebuffDuration();
	}
	return 0.f;
}

void UMayhemAbilitySystemBPLibrary::SetDebuffDuration(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, float InDuration)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetDebuffDuration(InDuration);
	}
}

float UMayhemAbilitySystemBPLibrary::GetDebuffFrequency(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetDebuffFrequency();
	}
	return 0.f;
}

void UMayhemAbilitySystemBPLibrary::SetDebuffFrequency(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, float InFrequency)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetDebuffFrequency(InFrequency);
	}
}

FGameplayTag UMayhemAbilitySystemBPLibrary::GetDamageType(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		if (MayhemEffectContext->GetDamageType().IsValid())
		{
			return *MayhemEffectContext->GetDamageType();
		}
	}
	return FGameplayTag();
}

void UMayhemAbilitySystemBPLibrary::SetDamageType(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InDamageType)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		const TSharedPtr<FGameplayTag> DamageType = MakeShared<FGameplayTag>(InDamageType);
		MayhemEffectContext->SetDamageType(DamageType);
	}
}

FVector UMayhemAbilitySystemBPLibrary::GetDeathImpulse(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetDeathImpulse();
	}
	return FVector::ZeroVector;
}

void UMayhemAbilitySystemBPLibrary::SetDeathImpulse(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, const FVector& InImpulse)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetDeathImpulse(InImpulse);
	}
}

FVector UMayhemAbilitySystemBPLibrary::GetKnockbackForce(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetKnockbackForce();
	}
	return FVector::ZeroVector;
}

void UMayhemAbilitySystemBPLibrary::SetKnockbackForce(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, const FVector& InForce)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetKnockbackForce(InForce);
	}
}

bool UMayhemAbilitySystemBPLibrary::IsRadialDamage(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->IsRadialDamage();
	}
	return false;
}

void UMayhemAbilitySystemBPLibrary::SetIsRadialDamage(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, bool bInIsRadialDamage)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetIsRadialDamage(bInIsRadialDamage);
	}
}

float UMayhemAbilitySystemBPLibrary::GetRadialDamageInnerRadius(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetRadialDamageInnerRadius();
	}
	return 0.f;
}

void UMayhemAbilitySystemBPLibrary::SetRadialDamageInnerRadius(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, float InInnerRadius)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetRadialDamageInnerRadius(InInnerRadius);
	}
}

float UMayhemAbilitySystemBPLibrary::GetRadialDamageOuterRadius(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetRadialDamageOuterRadius();
	}
	return 0.f;
}

void UMayhemAbilitySystemBPLibrary::SetRadialDamageOuterRadius(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, float InOuterRadius)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetRadialDamageOuterRadius(InOuterRadius);
	}
}

FVector UMayhemAbilitySystemBPLibrary::GetRadialDamageOrigin(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetRadialDamageOrigin();
	}
	return FVector::ZeroVector;
}

void UMayhemAbilitySystemBPLibrary::SetRadialDamageOrigin(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, const FVector& InOrigin)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetRadialDamageOrigin(InOrigin);
	}
}

FGameplayTag UMayhemAbilitySystemBPLibrary::GetAbilityTag(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		if (MayhemEffectContext->GetAbilityTag().IsValid())
		{
			return *MayhemEffectContext->GetAbilityTag();
		}
	}
	return FGameplayTag();
}

void UMayhemAbilitySystemBPLibrary::SetAbilityTag(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InAbilityTag)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		const TSharedPtr<FGameplayTag> AbilityTag = MakeShared<FGameplayTag>(InAbilityTag);
		MayhemEffectContext->SetAbilityTag(AbilityTag);
	}
}

float UMayhemAbilitySystemBPLibrary::GetChaosGain(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<const FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return MayhemEffectContext->GetChaosGain();
	}
	return 0.f;
}

void UMayhemAbilitySystemBPLibrary::SetChaosGain(UPARAM(ref)FGameplayEffectContextHandle& EffectContextHandle, float InChaosGain)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetChaosGain(InChaosGain);
	}
}

void UMayhemAbilitySystemBPLibrary::SetTargetASCDamageEffectParam(UPARAM(ref)FDamageEffectParams& DamageEffectParams, UAbilitySystemComponent* TargetASC)
{
	DamageEffectParams.TargetAbilitySystemComponent = TargetASC;
}

void UMayhemAbilitySystemBPLibrary::SetDamageOverrideDamageEffectParam(UPARAM(ref)FDamageEffectParams& DamageEffectParams, float InDamageOverride)
{
	DamageEffectParams.BaseDamage = InDamageOverride;
}

//This function takes a gameplay effect context handle and casts to Mayhem Effect Context so that it can call the setter for critical hits
void UMayhemAbilitySystemBPLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetIsCriticalHit(bInIsCriticalHit);
	}
}

void UMayhemAbilitySystemBPLibrary::GetLivePlayersWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors, const TArray<AActor*>& ActorsToIgnore, float Radius, const FVector& SphereOrigin)
{
	//Note - much of this code is pulled/modified from gameplaystatics->ApplyRadialDamageWithFalloff
	FCollisionQueryParams SphereParams;
	SphereParams.AddIgnoredActors(ActorsToIgnore);

	TArray<FOverlapResult> Overlaps;
	if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		//Get all the overlapping objects that aren't part of sphere params ignore actors collection
		World->OverlapMultiByObjectType(Overlaps, SphereOrigin, FQuat::Identity, FCollisionObjectQueryParams(FCollisionObjectQueryParams::InitType::AllDynamicObjects), FCollisionShape::MakeSphere(Radius), SphereParams);
		//Get actors that overlap with potential hit (must be alive and implementing combat interface)
		for (FOverlapResult& Overlap : Overlaps)
		{
			if (Overlap.GetActor()->Implements<UCombatInterface>() && !ICombatInterface::Execute_IsDead(Overlap.GetActor()))
			{
				OutOverlappingActors.AddUnique(ICombatInterface::Execute_GetAvatar(Overlap.GetActor()));
			}
		}
	}
}

bool UMayhemAbilitySystemBPLibrary::IsNotFriend(AActor* FirstActor, AActor* SecondActor)
{
	const bool bBothArePlayers = FirstActor->ActorHasTag(FName("Player")) && SecondActor->ActorHasTag(FName("Player"));
	const bool bBothAreEnemies = FirstActor->ActorHasTag(FName("Enemy")) && SecondActor->ActorHasTag(FName("Enemy"));
	const bool bFriends = bBothArePlayers || bBothAreEnemies;

	return !bFriends;
}

FGameplayEffectContextHandle UMayhemAbilitySystemBPLibrary::ApplyDamageEffect(const FDamageEffectParams& DamageEffectParams)
{
	const FMayhemGameplayTags& GameplayTags = FMayhemGameplayTags::Get();
	const AActor* SourceAvatarActor = DamageEffectParams.SourceAbilitySystemComponent->GetAvatarActor(); //Used to apply source actor object to effect context handle being built

	//Build the effect context handle for use in make outgoing spec. This is needed to apply the sepc to self
	FGameplayEffectContextHandle EffectContextHandle = DamageEffectParams.SourceAbilitySystemComponent->MakeEffectContext();
	EffectContextHandle.AddSourceObject(SourceAvatarActor);
	SetDeathImpulse(EffectContextHandle, DamageEffectParams.DeathImpulse); //Set the death impulse for the context to handle. 
	SetKnockbackForce(EffectContextHandle, DamageEffectParams.KnockbackForce); //Set the knockback force for the context to handle.

	//Note: Setting these here is fine because these won't actually be serialized in MayhemAbilityTypes if bIsRadialDamage = false
	SetIsRadialDamage(EffectContextHandle, DamageEffectParams.bIsRadialDamage);
	SetRadialDamageInnerRadius(EffectContextHandle, DamageEffectParams.RadialDamageInnerRadius);
	SetRadialDamageOuterRadius(EffectContextHandle, DamageEffectParams.RadialDamageOuterRadius);
	SetRadialDamageOrigin(EffectContextHandle, DamageEffectParams.RadialDamageOrigin);

	SetIsBlockedHit(EffectContextHandle, DamageEffectParams.bIsBlockedhit);

	SetAbilityTag(EffectContextHandle, DamageEffectParams.AbilityTag);
	SetChaosGain(EffectContextHandle, DamageEffectParams.ChaosGain);

	const FGameplayEffectSpecHandle SpecHandle = DamageEffectParams.SourceAbilitySystemComponent->MakeOutgoingSpec(DamageEffectParams.DamageGameplayEffectClass, DamageEffectParams.AbilityLevel, EffectContextHandle);

	//Assign set by caller magnitudes - these are carried along with the spec
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamageEffectParams.DamageType, DamageEffectParams.BaseDamage);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Chance, DamageEffectParams.DebuffChance);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Damage, DamageEffectParams.DebuffDamage);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Duration, DamageEffectParams.DebuffDuration);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Frequency, DamageEffectParams.DebuffFrequency);

	DamageEffectParams.TargetAbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
	return EffectContextHandle;
}

TArray<FRotator> UMayhemAbilitySystemBPLibrary::EvenlySpacedRotators(const FVector& Forward, const FVector& Axis, float Spread, int32 NumRotators)
{
	TArray<FRotator> Rotators;

	const FVector LeftOfSpread = Forward.RotateAngleAxis(-Spread / 2.f, Axis);
	if (NumRotators > 1)
	{
		const float DeltaSpread = Spread / (NumRotators - 1); //Must be NumProjectiles - 1 to get the correct spread - eg. 2 projectiles would mean one arrow is at -45 and second is at 0. By subtracting one we get -45 and 45
		for (int32 i = 0; i < NumRotators; i++)
		{
			const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, FVector::UpVector);
			//UKismetSystemLibrary::DrawDebugArrow(GetAvatarActorFromActorInfo(), SocketLocation, SocketLocation + Direction * 75.f, 2, FLinearColor::Red, 60.f, 2);
			Rotators.Add(Direction.Rotation());
		}
	}
	else
	{
		Rotators.Add(Forward.Rotation());
	}

	return Rotators;
}

TArray<FVector> UMayhemAbilitySystemBPLibrary::EvenlyRotatedVectors(const FVector& Forward, const FVector& Axis, float Spread, int32 NumVectors)
{
	TArray<FVector> Vectors;

	const FVector LeftOfSpread = Forward.RotateAngleAxis(-Spread / 2.f, Axis);
	if (NumVectors > 1)
	{
		const float DeltaSpread = Spread / (NumVectors - 1); //Must be NumProjectiles - 1 to get the correct spread - eg. 2 projectiles would mean one arrow is at -45 and second is at 0. By subtracting one we get -45 and 45
		for (int32 i = 0; i < NumVectors; i++)
		{
			const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, FVector::UpVector);
			//UKismetSystemLibrary::DrawDebugArrow(GetAvatarActorFromActorInfo(), SocketLocation, SocketLocation + Direction * 75.f, 2, FLinearColor::Red, 60.f, 2);
			Vectors.Add(Direction);
		}
	}
	else
	{
		Vectors.Add(Forward);
	}

	return Vectors;
}
