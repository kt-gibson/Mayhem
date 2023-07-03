// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "MayhemAssetManager.generated.h"

/**
 *	UMayhemAssetManager
 * 
 *	This class is a singleton for loading assets, including the gameplay tags singleton
 */
UCLASS()
class MAYHEM_API UMayhemAssetManager : public UAssetManager
{
	GENERATED_BODY()
	
public:
	static UMayhemAssetManager& Get();

protected:
	virtual void StartInitialLoading() override;

};
