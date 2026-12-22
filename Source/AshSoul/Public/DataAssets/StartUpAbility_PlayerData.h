// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "StartUpAbilityData.h"
#include "AshGameplayAbility/Ash_GameplayAbility.h"
#include "StartUpAbility_PlayerData.generated.h"
class UAsh_Player_GameplayAbility;
/**
 * 
 */
USTRUCT(BlueprintType)
struct FAshPlayerAbilitySet
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="InputTag"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UAsh_GameplayAbility> AbilityToGrant;


	bool IsValid() const
	{
		return InputTag.IsValid() && AbilityToGrant;
	}
};


UCLASS()
class ASHSOUL_API UStartUpAbility_PlayerData : public UStartUpAbilityData
{
	GENERATED_BODY()

public:
	virtual void
	GiveToAbilitySystemComponent(TObjectPtr<UAsh_AbilitySystemComponent> ASCToGive, int32 ApplyLevel = 1) override;

private:
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilityData", meta=(TitleProperty="InputTag"))
	TArray<FAshPlayerAbilitySet> PlayerStartAbilities;
};
