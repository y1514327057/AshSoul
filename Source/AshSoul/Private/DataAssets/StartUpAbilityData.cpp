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
}
