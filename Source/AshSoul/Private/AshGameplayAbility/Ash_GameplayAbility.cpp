// Fill out your copyright notice in the Description page of Project Settings.


#include "AshGameplayAbility/Ash_GameplayAbility.h"

#include "AbilitySystemComponent.h"
#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AshTags/AshTags.h"
#include "Component/CombatComponent/PawnCombatComponent.h"
#include "GameplayEffect.h"
#include "AshTypes/AshEnumTyps.h"

FGameplayEffectSpecHandle UAsh_GameplayAbility::MakeDamageEffectSpecHandle(
	TSubclassOf<UGameplayEffect> EffectClass, float InBaseDamage)
{
	if (!EffectClass || !CurrentActorInfo)
	{
		return FGameplayEffectSpecHandle();
	}

	UAsh_AbilitySystemComponent* ASC = GetAshAbilitySystemComponentFromActorInfo();
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!IsValid(ASC) || !IsValid(AvatarActor))
	{
		return FGameplayEffectSpecHandle();
	}

	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
	ContextHandle.SetAbility(this);
	ContextHandle.AddSourceObject(AvatarActor);
	// 沿用当前教程设置：由角色发起并直接造成效果。
	ContextHandle.AddInstigator(AvatarActor, AvatarActor);

	FGameplayEffectSpecHandle EffectSpecHandle = ASC->MakeOutgoingSpec(
		EffectClass,
		GetAbilityLevel(),
		ContextHandle);

	if (EffectSpecHandle.IsValid())
	{
		EffectSpecHandle.Data->SetSetByCallerMagnitude(
			AshTags::SharedSetByCaller::BaseDamage,
			InBaseDamage);
	}

	return EffectSpecHandle;
}

FActiveGameplayEffectHandle UAsh_GameplayAbility::NativeApplyEffectSpecHandleToTarget(AActor* TargetActor,
	const FGameplayEffectSpecHandle& InSpecHandle)
{
	if (!CurrentActorInfo
		|| !IsValid(TargetActor)
		|| !InSpecHandle.IsValid())
	{
		return FActiveGameplayEffectHandle();
	}
	// 攻击者的 ASC。
	UAsh_AbilitySystemComponent* SourceASC =
		GetAshAbilitySystemComponentFromActorInfo();

	// 被攻击目标的 ASC。
	UAbilitySystemComponent* TargetASC =
		UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(
			TargetActor);

	if (!IsValid(SourceASC) || !IsValid(TargetASC))
	{
		return FActiveGameplayEffectHandle();
	}

	return SourceASC->ApplyGameplayEffectSpecToTarget(
		*InSpecHandle.Data,
		TargetASC);
}

FActiveGameplayEffectHandle UAsh_GameplayAbility::BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor,
	const FGameplayEffectSpecHandle& InSpecHandle, EAshGEApplyValid& OutApplyValid)
{
	FActiveGameplayEffectHandle ApplyEffectSpecHandleToTarget = NativeApplyEffectSpecHandleToTarget(
		TargetActor, InSpecHandle);
	OutApplyValid = ApplyEffectSpecHandleToTarget.WasSuccessfullyApplied()
		                ? EAshGEApplyValid::Successful
		                : EAshGEApplyValid::Failed;
	return ApplyEffectSpecHandleToTarget;
}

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
