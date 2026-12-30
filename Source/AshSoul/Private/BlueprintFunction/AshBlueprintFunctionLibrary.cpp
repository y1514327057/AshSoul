// Fill out your copyright notice in the Description page of Project Settings.


#include "BlueprintFunction/AshBlueprintFunctionLibrary.h"

#include "AbilitySystemGlobals.h"
#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AshTypes/AshEnumTyps.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerState.h"
#include "Interfaces/PawnInterface.h"

UAsh_AbilitySystemComponent* UAshBlueprintFunctionLibrary::NativeGetAshASCFromActor(AActor* InActor)
{
	if (!IsValid(InActor))
	{
		return nullptr;
	}

	// GAS 会优先查询 IAbilitySystemInterface，之后才查 Actor 自身的组件。
	// AAsh_PlayerCharacter 的接口实现会转到 AAsh_PlayerState，因此不能只 FindComponentByClass。
	UAsh_AbilitySystemComponent* ASC = Cast<UAsh_AbilitySystemComponent>(
		UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(InActor, true));
	if (IsValid(ASC))
	{
		return ASC;
	}

	// 兼容没有实现接口的 Pawn，以及从 Controller 蓝图直接传入 Self 的情况。
	APlayerState* PlayerState = nullptr;
	if (const APawn* Pawn = Cast<APawn>(InActor))
	{
		PlayerState = Pawn->GetPlayerState();
	}
	else if (const AController* Controller = Cast<AController>(InActor))
	{
		PlayerState = Controller->GetPlayerState<APlayerState>();
	}

	if (!IsValid(PlayerState))
	{
		return nullptr;
	}

	ASC = Cast<UAsh_AbilitySystemComponent>(
		UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(PlayerState, true));
	return IsValid(ASC) ? ASC : nullptr;
}

UAsh_AbilitySystemComponent* UAshBlueprintFunctionLibrary::GetAshASCFromActor(AActor* InActor)
{
	return NativeGetAshASCFromActor(InActor);
}

void UAshBlueprintFunctionLibrary::AddGameplayTagToActorIfNone(AActor* InActor, FGameplayTag TagToAdd)
{
	if (!TagToAdd.IsValid())
	{
		return;
	}

	UAsh_AbilitySystemComponent* ASC = NativeGetAshASCFromActor(InActor);
	if (!ASC)
	{
		return;
	}

	FGameplayTagContainer OwnedTags;
	ASC->GetOwnedGameplayTags(OwnedTags);
	if (!OwnedTags.HasTagExact(TagToAdd))
	{
		ASC->AddLooseGameplayTag(TagToAdd);
	}
}

void UAshBlueprintFunctionLibrary::RemoveGameplayTagFromActorIfFound(AActor* InActor, FGameplayTag TagToRemove)
{
	if (!TagToRemove.IsValid())
	{
		return;
	}

	UAsh_AbilitySystemComponent* ASC = NativeGetAshASCFromActor(InActor);
	if (!ASC)
	{
		return;
	}

	FGameplayTagContainer OwnedTags;
	ASC->GetOwnedGameplayTags(OwnedTags);
	if (OwnedTags.HasTagExact(TagToRemove))
	{
		ASC->RemoveLooseGameplayTag(TagToRemove);
	}
}

bool UAshBlueprintFunctionLibrary::NativeDoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck,
                                                          bool bExactMatch)
{
	if (!TagToCheck.IsValid())
	{
		return false;
	}

	UAsh_AbilitySystemComponent* ASC = NativeGetAshASCFromActor(InActor);
	if (!ASC)
	{
		return false;
	}

	if (!bExactMatch)
	{
		return ASC->HasMatchingGameplayTag(TagToCheck);
	}

	FGameplayTagContainer OwnedTags;
	ASC->GetOwnedGameplayTags(OwnedTags);
	return OwnedTags.HasTagExact(TagToCheck);
}

void UAshBlueprintFunctionLibrary::BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck,
                                                       EAshTagCheckResult& OutResult, bool bExactMatch)
{
	OutResult = NativeDoesActorHaveTag(InActor, TagToCheck, bExactMatch)
		            ? EAshTagCheckResult::Yes
		            : EAshTagCheckResult::No;
}

UPawnCombatComponent* UAshBlueprintFunctionLibrary::NativeGetPawnCombatComponentFromActor(AActor* InActor)
{
	if (!IsValid(InActor))
	{
		return nullptr;
	}

	// 尝试取得 Actor 实现的 C++ 接口。
	if (IPawnInterface* PawnInterface = Cast<IPawnInterface>(InActor))
	{
		return PawnInterface->GetPawnCombatComponent();
	}

	return nullptr;
}

UPawnCombatComponent* UAshBlueprintFunctionLibrary::GetPawnCombatComponentFromActor(AActor* InActor,
	EAshCombatComponentValid& OutValidType)
{
	UPawnCombatComponent* GetPawnCombatComponentFromActor = NativeGetPawnCombatComponentFromActor(InActor);
	OutValidType = GetPawnCombatComponentFromActor
		               ? EAshCombatComponentValid::Valid
		               : EAshCombatComponentValid::Invalid;
	return GetPawnCombatComponentFromActor;
}
