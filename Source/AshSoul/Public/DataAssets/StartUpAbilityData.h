// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "StartUpAbilityData.generated.h"

class UGameplayEffect;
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
	//通用启动能力，例如生成初始武器  	开局授予
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilityData")
	TArray<TSubclassOf<UAsh_GameplayAbility>> StartAbilities;
	//	受击、硬直等反应能力  同样在开局授予，发生对应事件时再请求激活
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilityData")
	TArray<TSubclassOf<UAsh_GameplayAbility>> ReactAbilities;
	// 放在类的 protected 区域。
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilityDataEffects")
	TArray<TSubclassOf<UGameplayEffect>> StartUpGameplayEffects;

	virtual void GrantAbilities(TArray<TSubclassOf<UAsh_GameplayAbility>> InAbilitiesToGive,
	                            TObjectPtr<UAsh_AbilitySystemComponent> ASCComponent, int32 ApplyLevel = 1);
};
