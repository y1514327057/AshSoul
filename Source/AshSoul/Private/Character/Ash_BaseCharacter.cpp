// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Ash_BaseCharacter.h"

#include "AbilitySystemComponent.h"
#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AttributeSet/Ash_AttributeSet.h"
#include "Weapon/Weapon.h"


// Sets default values
AAsh_BaseCharacter::AAsh_BaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
}

UAbilitySystemComponent* AAsh_BaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}

UAsh_AttributeSet* AAsh_BaseCharacter::GetAttributeSet() const
{
	return nullptr;
}

AWeapon* AAsh_BaseCharacter::GetCurrentWeapon() const
{
	return CurrentWeapon;
}

UPawnCombatComponent* AAsh_BaseCharacter::GetPawnCombatComponent() const
{
	return nullptr;;
}

void AAsh_BaseCharacter::GiveStartAbilities()
{
	if (!GetAbilitySystemComponent())return;
	for (auto& Ability : StartAbilities)
	{
		FGameplayAbilitySpec GameplayAbilitySpec = FGameplayAbilitySpec(Ability);
		GetAbilitySystemComponent()->GiveAbility(GameplayAbilitySpec);
	}
}
