// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "StartUpAbilityData.generated.h"

class UAsh_AbilitySystemComponent;
class UAsh_GameplayAbility;
/**
 * 
 */
UCLASS()
class ASHSOUL_API UStartUpAbilityData : public UDataAsset
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(TObjectPtr<UAsh_AbilitySystemComponent> ASCToGive,
	                                          int32 ApplyLevel = 1);

protected:
	//初始能力
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilityData")
	TArray<TSubclassOf<UAsh_GameplayAbility>> StartAbilities;
	//受击能力
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilityData")
	TArray<TSubclassOf<UAsh_GameplayAbility>> ReactAbilities;


	virtual void GrantAbilities(TArray<TSubclassOf<UAsh_GameplayAbility>> InAbilitiesToGive,
	                            TObjectPtr<UAsh_AbilitySystemComponent> ASCComponent, int32 ApplyLevel = 1);
	
	
};
