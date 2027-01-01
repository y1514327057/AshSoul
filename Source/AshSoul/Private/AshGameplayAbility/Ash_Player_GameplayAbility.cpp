// Fill out your copyright notice in the Description page of Project Settings.


#include "AshGameplayAbility/Ash_Player_GameplayAbility.h"

#include "Character/Ash_PlayerCharacter.h"
#include "Component/CombatComponent/PawnCombatComponent.h"
#include "Component/CombatComponent/PlayerCombatComponent.h"
#include "Controller/Ash_Controller.h"
#include "GameplayEffect.h"


AAsh_PlayerCharacter* UAsh_Player_GameplayAbility::GetAsh_PlayerCharacter()
{
	if (!CachedPlayerCharacter.IsValid())
	{
		CachedPlayerCharacter = Cast<AAsh_PlayerCharacter>(CurrentActorInfo->AvatarActor);
	}
	return CachedPlayerCharacter.IsValid() ? CachedPlayerCharacter.Get() : nullptr;
}

AAsh_Controller* UAsh_Player_GameplayAbility::GetAsh_PlayerController()
{
	if (!CachedPlayerController.IsValid())
	{
		CachedPlayerController = Cast<AAsh_Controller>(CurrentActorInfo->PlayerController);
	}
	return CachedPlayerController.IsValid() ? CachedPlayerController.Get() : nullptr;
}

UPlayerCombatComponent* UAsh_Player_GameplayAbility::GetPlayerCombatComponent()
{
	AAsh_PlayerCharacter* AshCharacter = GetAsh_PlayerCharacter();

	if (!AshCharacter)
	{
		return nullptr;
	}

	return Cast<UPlayerCombatComponent>(
		AshCharacter->GetPawnCombatComponent()
	);
}

FGameplayEffectSpecHandle UAsh_Player_GameplayAbility::MakePlayerDamageEffectSpecHandle(
	TSubclassOf<UGameplayEffect> EffectClass, float InBaseDamage, FGameplayTag InCurrentWeaponTypeTag,
	int32 InCurrentComboCount)
{
	//调用父类
	FGameplayEffectSpecHandle GameplayEffectSpecHandle = MakeDamageEffectSpecHandle(
		EffectClass,
		InBaseDamage);

	// 在公共基础伤害之外，附加玩家当前类型对应的连招次数。
	if (GameplayEffectSpecHandle.IsValid() && InCurrentWeaponTypeTag.IsValid())
	{
		GameplayEffectSpecHandle.Data->SetSetByCallerMagnitude(
			InCurrentWeaponTypeTag,
			static_cast<float>(InCurrentComboCount));
	}

	return GameplayEffectSpecHandle;
}
