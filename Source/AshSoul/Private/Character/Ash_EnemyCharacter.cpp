// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Ash_EnemyCharacter.h"

#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AttributeSet/Ash_AttributeSet.h"
#include "PlayerState/Ash_PlayerState.h"


// Sets default values
AAsh_EnemyCharacter::AAsh_EnemyCharacter()
{
	AbilitySystemComponent =
		CreateDefaultSubobject<UAsh_AbilitySystemComponent>(
			TEXT("AbilitySystemComponent"));

	AttributeSet =
		CreateDefaultSubobject<UAsh_AttributeSet>(
			TEXT("AttributeSet"));

	AbilitySystemComponent->SetIsReplicated(true);

	AbilitySystemComponent->SetReplicationMode(
		EGameplayEffectReplicationMode::Minimal);
}

void AAsh_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	if (HasAuthority())
	{
		GiveStartAbilities();
	}
}


UAbilitySystemComponent*
AAsh_EnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent.Get();
}

UAsh_AttributeSet*
AAsh_EnemyCharacter::GetAttributeSet() const
{
	return AttributeSet.Get();
}

UPawnCombatComponent* AAsh_EnemyCharacter::GetPawnCombatComponent() const
{
	return Super::GetPawnCombatComponent();
}
