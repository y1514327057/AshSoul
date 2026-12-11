// Fill out your copyright notice in the Description page of Project Settings.


#include "AshGameplayAbility/Abilities/Ash_GA_Light_Attack.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Character/Ash_BaseCharacter.h"
#include "DataAssets/WeaponData.h"
#include "Weapon/Weapon.h"

void UAsh_GA_Light_Attack::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                           const FGameplayAbilityActorInfo* ActorInfo,
                                           const FGameplayAbilityActivationInfo ActivationInfo,
                                           const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	//能力激活

	// 获取当前角色
	AAsh_BaseCharacter* Character =
		Cast<AAsh_BaseCharacter>(GetAvatarActorFromActorInfo());

	if (!Character)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 获取当前武器
	AWeapon* CurrentWeapon = Character->GetCurrentWeapon();

	if (!CurrentWeapon)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 获取当前武器数据
	CurrentWeaponData = CurrentWeapon->GetWeaponData();

	if (!CurrentWeaponData || CurrentWeaponData->LightAttackMontages.IsEmpty())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 初始化连段
	ComboIndex = 0;

	// 播放第一段攻击
	UAnimMontage* AttackMontage  = CurrentWeaponData->LightAttackMontages[ComboIndex];


	//创建蒙太奇任务
	UAbilityTask_PlayMontageAndWait* MontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage);
	MontageTask->ReadyForActivation();
}
