// Fill out your copyright notice in the Description page of Project Settings.


#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"

#include "AshTypes/AshStructTypes.h"


void UAsh_AbilitySystemComponent::AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (!InputTag.IsValid())return;
	for (const auto& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))continue;
		TryActivateAbility(AbilitySpec.Handle);
	}
}

void UAsh_AbilitySystemComponent::AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (!InputTag.IsValid())return;
	for (const auto& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))continue;
		TryActivateAbility(AbilitySpec.Handle);
	}
}
void UAsh_AbilitySystemComponent::GrantPlayerWeaponAbilities(
	const TArray<FAshInputAbilityBinding>& InDefaultWeaponAbilities,
	int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilityHandles)
{
	if (!IsOwnerActorAuthoritative() ||
		InDefaultWeaponAbilities.IsEmpty())
	{
		return;
	}

	for (const FAshInputAbilityBinding& AbilitySet : InDefaultWeaponAbilities)
	{
		if (!AbilitySet.IsValid())
		{
			continue;
		}

		// 根据能力类，创建一份待授予的能力记录
		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);

		// 记录来源角色和能力等级
		AbilitySpec.SourceObject = GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;

		// 输入系统通过这个 Tag 找到对应能力
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(
			AbilitySet.InputTag);

		const FGameplayAbilitySpecHandle GrantedHandle =
			GiveAbility(AbilitySpec);

		if (GrantedHandle.IsValid())
		{
			OutGrantedAbilityHandles.Add(GrantedHandle);
		}
	}
}

void UAsh_AbilitySystemComponent::RemoveGrantedAbilities(
TArray<FGameplayAbilitySpecHandle>& InGrantedAbilityHandles)
{
	if (InGrantedAbilityHandles.IsEmpty())return;

	for (const auto& AbilitySpecHandle : InGrantedAbilityHandles)
	{
		if (AbilitySpecHandle.IsValid())
		{
			ClearAbility(AbilitySpecHandle);
		}
	}
	InGrantedAbilityHandles.Empty();
}
