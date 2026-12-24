// Fill out your copyright notice in the Description page of Project Settings.


#include "AshGameplayAbility/Ash_GameplayAbility.h"

#include "AbilitySystemComponent.h"
#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "Component/CombatComponent/PawnCombatComponent.h"

void UAsh_GameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);
	if (AshAbilityType == EAshAbilityType::OnGiven)
	{
		if (ActorInfo && !Spec.IsActive())
		{
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
		}
	}
}

void UAsh_GameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
                                      const FGameplayAbilityActorInfo* ActorInfo,
                                      const FGameplayAbilityActivationInfo ActivationInfo,
                                      bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	if (AshAbilityType == EAshAbilityType::OnGiven)
	{
		if (ActorInfo)
		{
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);
		}
	}
}

UPawnCombatComponent* UAsh_GameplayAbility::GetPawnCombatComponent() const
{
	return GetAvatarActorFromActorInfo()->FindComponentByClass<UPawnCombatComponent>();
}

UAsh_GameplayAbility* UAsh_GameplayAbility::GetAsh_GameplayAbility() const
{
	return Cast<UAsh_GameplayAbility>(CurrentActorInfo->AbilitySystemComponent);
}

UAsh_AbilitySystemComponent* UAsh_GameplayAbility::GetAshAbilitySystemComponentFromActorInfo() const
{
	return Cast<UAsh_AbilitySystemComponent>(
		GetAbilitySystemComponentFromActorInfo());
}
