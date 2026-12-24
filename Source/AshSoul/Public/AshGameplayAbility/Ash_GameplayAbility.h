// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Ash_GameplayAbility.generated.h"


class UAsh_AbilitySystemComponent;
class AAsh_Controller;
class UPawnCombatComponent;

UENUM(BlueprintType)
enum class EAshAbilityType : uint8
{
	OnTrigger,
	OnGiven,
};

//基类

UCLASS()
class ASHSOUL_API UAsh_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

protected:
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	                        const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility,
	                        bool bWasCancelled) override;

	UPROPERTY(EditDefaultsOnly, Category="Ability")
	EAshAbilityType AshAbilityType = EAshAbilityType::OnTrigger;


	// Pure 是“纯”的意思，BlueprintPure 表示把函数暴露为蓝图中的“纯函数节点”。
	//战斗组件
	UFUNCTION(BlueprintPure, Category="Ability")
	UPawnCombatComponent* GetPawnCombatComponent() const;
	
	UFUNCTION(BlueprintPure, Category="Ability")
	UAsh_GameplayAbility* GetAsh_GameplayAbility() const;
	
	// 获取本项目的 ASC 子类
	UFUNCTION(BlueprintPure, Category = "Ash|Ability")
	UAsh_AbilitySystemComponent*
	GetAshAbilitySystemComponentFromActorInfo() const;
};
