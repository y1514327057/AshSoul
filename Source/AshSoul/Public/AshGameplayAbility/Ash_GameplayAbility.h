// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayEffectTypes.h"
#include "Ash_GameplayAbility.generated.h"


enum class EAshGEApplyValid : uint8;
class UAsh_AbilitySystemComponent;
class AAsh_Controller;
class UPawnCombatComponent;
class UGameplayEffect;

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

public:
	// 玩家和敌人共用：创建伤害 Spec，并填写本次基础伤害。
	UFUNCTION(BlueprintPure, Category="Ash|Ability")
	FGameplayEffectSpecHandle MakeDamageEffectSpecHandle(
		TSubclassOf<UGameplayEffect> EffectClass,
		float InBaseDamage);

	// 将准备好的效果 Spec 应用到目标。
	FActiveGameplayEffectHandle NativeApplyEffectSpecHandleToTarget(
		AActor* TargetActor,
		const FGameplayEffectSpecHandle& InSpecHandle);

	UFUNCTION(BlueprintCallable, Category="Ash|Ability",
		meta=(DisplayName="Apply Effect Spec To Target",ExpandEnumAsExecs="OutApplyValid"))
	FActiveGameplayEffectHandle BP_ApplyEffectSpecHandleToTarget(
		AActor* TargetActor,
		const FGameplayEffectSpecHandle& InSpecHandle,
		EAshGEApplyValid& OutApplyValid);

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
