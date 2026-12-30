// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StartUpAbilityData.h"
#include "StartUpAbility_EnemyData.generated.h"

class UGameplayEffect;
class UAsh_EnemyGameplayAbility;
/**
 * 
 */
UCLASS()
class ASHSOUL_API UStartUpAbility_EnemyData : public UStartUpAbilityData
{
	GENERATED_BODY()

public:
	virtual void
	GiveToAbilitySystemComponent(TObjectPtr<UAsh_AbilitySystemComponent> ASCToGive, int32 ApplyLevel = 1) override;

protected:


private:
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilityData")
	TArray<TSubclassOf<UAsh_EnemyGameplayAbility>> EnemyAbilities;
};
