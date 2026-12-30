// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpAbilityData.h"

#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AshGameplayAbility/Ash_GameplayAbility.h"

void UStartUpAbilityData::GiveToAbilitySystemComponent(TObjectPtr<UAsh_AbilitySystemComponent> ASCToGive,
                                                       int32 ApplyLevel)
{
	check(ASCToGive);
	GrantAbilities(StartAbilities, ASCToGive, ApplyLevel);
	GrantAbilities(ReactAbilities, ASCToGive, ApplyLevel);
}

void UStartUpAbilityData::GrantAbilities(TArray<TSubclassOf<UAsh_GameplayAbility>> InAbilitiesToGive,
                                         TObjectPtr<UAsh_AbilitySystemComponent> ASCComponent, int32 ApplyLevel)
{
	if (InAbilitiesToGive.IsEmpty())return;
	
	for (const auto& GrantAbility : InAbilitiesToGive)
	{
		if (!GrantAbility)continue;
		FGameplayAbilitySpec AbilitySpec(GrantAbility, ApplyLevel);
		ASCComponent->GiveAbility(AbilitySpec);
	}
	if (!StartUpGameplayEffects.IsEmpty())
	{
		for (const TSubclassOf<UGameplayEffect>& EffectClass
			 : StartUpGameplayEffects)
		{
			// 没有配置效果类，就跳过这一项。
			if (!EffectClass)
			{
				continue;
			}

			// 取得这个 GE 类的默认对象，读取蓝图中配置的效果。
			const UGameplayEffect* EffectCDO =
				EffectClass->GetDefaultObject<UGameplayEffect>();

			// 把效果应用到传入的 ASC 自己身上。
			ASCComponent->ApplyGameplayEffectToSelf(
				EffectCDO,
				ApplyLevel,
				ASCComponent->MakeEffectContext()
			);
		}
	}
}
