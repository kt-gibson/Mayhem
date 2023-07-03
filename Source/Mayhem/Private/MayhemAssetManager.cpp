// Fill out your copyright notice in the Description page of Project Settings.


#include "MayhemAssetManager.h"
#include "MayhemGameplayTags.h"

UMayhemAssetManager& UMayhemAssetManager::Get()
{
	check(GEngine);

	UMayhemAssetManager* MayhemAssetManager = Cast<UMayhemAssetManager>(GEngine->AssetManager);
	return *MayhemAssetManager;
}

void UMayhemAssetManager::StartInitialLoading()
{
	Super::StartInitialLoading();

	FMayhemGameplayTags::InitializeNativeGameplayTags();
}
