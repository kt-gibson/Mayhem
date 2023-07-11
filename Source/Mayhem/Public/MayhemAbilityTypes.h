#pragma once

#include "GameplayEffectTypes.h"
#include "MayhemAbilityTypes.generated.h"

/*
*	MayhemAbilityTypes
* 
*	This class contains custom ability types / data structures that extend on the base versions found in GAS
*/

//FMayhemGameplayEffectContext - This struct inherits from GAS' FGameplayEffectContext struct and is extended to include custom information relevant to Mayhem's implementation of GAS
USTRUCT(BlueprintType)
struct FMayhemGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

public:
	bool IsCriticalHit() const { return bIsCriticalHit; }
	void SetIsCriticalHit(bool bInIsCriticalHit) { bIsCriticalHit = bInIsCriticalHit; }

	virtual UScriptStruct* GetScriptStruct() const //Overridden from GameplayEffectTypes
	{
		return FGameplayEffectContext::StaticStruct();
	}

	/** Creates a copy of this context, used to duplicate for later modifications */
	virtual FGameplayEffectContext* Duplicate() const
	{
		FGameplayEffectContext* NewContext = new FGameplayEffectContext();
		*NewContext = *this;
		if (GetHitResult())
		{
			// Does a deep copy of the hit result
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		return NewContext;
	}

	//Custom serialization, subclasses must override this
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess); //Overridden from GameplayEffectTypes

protected:
	UPROPERTY()
	bool bIsCriticalHit = false;

};

template<>
struct TStructOpsTypeTraits<FMayhemGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FMayhemGameplayEffectContext>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};