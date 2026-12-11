// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ash_GA_Attack.h"
#include "Ash_GA_Light_Attack.generated.h"

class UWeaponData;
/**
 * 
 */
UCLASS()
class ASHSOUL_API UAsh_GA_Light_Attack : public UAsh_GA_Attack
{
	GENERATED_BODY()

public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;

protected:
	UPROPERTY()
	TObjectPtr<UWeaponData> CurrentWeaponData;

	
	// 当前攻击段数，从 0 开始
	int32 ComboIndex = 0;

	bool bComboInputQueued = false;


	bool bCanQueueCombo = false;
	
};
