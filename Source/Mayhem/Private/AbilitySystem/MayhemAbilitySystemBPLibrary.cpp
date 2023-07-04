// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MayhemAbilitySystemBPLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Mayhem/MayhemGameModeBase.h"
#include "Player/MayhemPlayerState.h"
#include "UI/WidgetController/MayhemWidgetController.h" //Widget controller will likely be used here for various UI related functions. It also has an include for ASC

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
