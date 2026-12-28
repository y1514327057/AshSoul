// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ash_GameplayAbility.h"
#include "Ash_EnemyGameplayAbility.generated.h"

class AAsh_EnemyCharacter;
class UEnemyCombatComponent;
class AAsh_PlayerCharacter;
/**
 * 
 */
UCLASS()
class ASHSOUL_API UAsh_EnemyGameplayAbility : public UAsh_GameplayAbility
{
	GENERATED_BODY()

public:
	// 获取当前执行能力的敌人角色。
	UFUNCTION(BlueprintPure, Category="Ash|Ability")
	AAsh_EnemyCharacter* GetEnemyCharacterFromActorInfo();

	// 获取敌人的战斗组件。
	UFUNCTION(BlueprintPure, Category="Ash|Ability")
	UEnemyCombatComponent* GetEnemyCombatComponent();

private:
	// 弱引用缓存，不阻止敌人角色被销毁。
	TWeakObjectPtr<AAsh_EnemyCharacter> CachedEnemyCharacter;
};
