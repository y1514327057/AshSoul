// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Ash_GameplayAbility.generated.h"


UENUM(BlueprintType)
enum class EAshAbilityType : uint8
{
	OnTrigger,
	OnGiven,
};

//基类

UCLASS()
class ASHSOUL_API UAsh_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

protected:
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	                        const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility,
	                        bool bWasCancelled) override;
	
	UPROPERTY(EditDefaultsOnly,Category="Ability")
	EAshAbilityType AshAbilityType= EAshAbilityType::OnTrigger;
};
