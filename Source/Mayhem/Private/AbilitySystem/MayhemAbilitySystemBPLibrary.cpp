// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Mayhem/MayhemGameModeBase.h"
#include "Player/MayhemPlayerState.h"
#include "UI/WidgetController/MayhemWidgetController.h" //Widget controller will likely be used here for various UI related functions. It also has an include for ASC
#include "MayhemAbilityTypes.h"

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

void UMayhemAbilitySystemBPLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC)
{
	AMayhemGameModeBase* MayhemGM = Cast<AMayhemGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (MayhemGM == nullptr) return;

	UCharacterClassInfo* CharacterClassInfo = MayhemGM->CharacterClassInfo;
	for (TSubclassOf<UGameplayAbility> AbilityClass : CharacterClassInfo->CommonAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		ASC->GiveAbility(AbilitySpec);
	}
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

//This function takes a gameplay effect context handle and casts to Mayhem Effect Context so that it can call the setter for critical hits
void UMayhemAbilitySystemBPLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit)
{
	if (FMayhemGameplayEffectContext* MayhemEffectContext = static_cast<FMayhemGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		MayhemEffectContext->SetIsCriticalHit(bInIsCriticalHit);
	}
}
