// Fill out your copyright notice in the Description page of Project Settings.


#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"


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
