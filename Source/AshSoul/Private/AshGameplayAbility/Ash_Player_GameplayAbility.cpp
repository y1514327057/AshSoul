// Fill out your copyright notice in the Description page of Project Settings.


#include "AshGameplayAbility/Ash_Player_GameplayAbility.h"

#include "Character/Ash_PlayerCharacter.h"
#include "Component/CombatComponent/PawnCombatComponent.h"
#include "Component/CombatComponent/PlayerCombatComponent.h"
#include "Controller/Ash_Controller.h"


AAsh_PlayerCharacter* UAsh_Player_GameplayAbility::GetAsh_PlayerCharacter()
{
	if (!CachedPlayerCharacter.IsValid())
	{
		CachedPlayerCharacter = Cast<AAsh_PlayerCharacter>(CurrentActorInfo->AvatarActor);
	}
	return CachedPlayerCharacter.IsValid() ? CachedPlayerCharacter.Get() : nullptr;
}

AAsh_Controller* UAsh_Player_GameplayAbility::GetAsh_PlayerController()
{
	if (!CachedPlayerController.IsValid())
	{
		CachedPlayerController = Cast<AAsh_Controller>(CurrentActorInfo->PlayerController);
	}
	return CachedPlayerController.IsValid() ? CachedPlayerController.Get() : nullptr;
}

UPlayerCombatComponent* UAsh_Player_GameplayAbility::GetPlayerCombatComponent()
{
	AAsh_PlayerCharacter* AshCharacter = GetAsh_PlayerCharacter();

	if (!AshCharacter)
	{
		return nullptr;
	}

	return Cast<UPlayerCombatComponent>(
		AshCharacter->GetPawnCombatComponent()
	);
}
