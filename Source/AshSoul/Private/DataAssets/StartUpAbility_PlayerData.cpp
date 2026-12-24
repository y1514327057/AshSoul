// Fill out your copyright notice in the Description page of Project Settings.

#include "DataAssets/StartUpAbility_PlayerData.h"

#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AshTypes/AshStructTypes.h"

void UStartUpAbility_PlayerData::GiveToAbilitySystemComponent(
    TObjectPtr<UAsh_AbilitySystemComponent> ASCToGive, int32 ApplyLevel) {
  Super::GiveToAbilitySystemComponent(ASCToGive, ApplyLevel);
  for (const auto &AbilitySet : PlayerStartAbilities) {
    if (!AbilitySet.IsValid())
      continue;
    FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
    // 记录这份能力的来源对象，这里设置为当前角色
    AbilitySpec.SourceObject = ASCToGive->GetAvatarActor();

    // 设置能力等级
    AbilitySpec.Level = ApplyLevel;

    // 给这份能力记录附上输入 Tag
    AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

    // 将能力授予 ASC
    ASCToGive->GiveAbility(AbilitySpec);
  }
}
