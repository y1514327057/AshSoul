// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerState/Ash_PlayerState.h"

#include "AbilitySystemComponent.h"
#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"

AAsh_PlayerState::AAsh_PlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAsh_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
}

UAbilitySystemComponent* AAsh_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
