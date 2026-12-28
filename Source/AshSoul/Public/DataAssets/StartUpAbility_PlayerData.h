// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "StartUpAbilityData.h"
#include "AshGameplayAbility/Ash_GameplayAbility.h"
#include "StartUpAbility_PlayerData.generated.h"
struct FAshInputAbilityBinding;
class UAsh_Player_GameplayAbility;
/**
 * 
 */


UCLASS()
class ASHSOUL_API UStartUpAbility_PlayerData : public UStartUpAbilityData
{
	GENERATED_BODY()

public:
	virtual void
	GiveToAbilitySystemComponent(TObjectPtr<UAsh_AbilitySystemComponent> ASCToGive, int32 ApplyLevel = 1) override;

private:
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilityData", meta=(TitleProperty="InputTag"))
	TArray<FAshInputAbilityBinding> PlayerStartAbilities;
};
