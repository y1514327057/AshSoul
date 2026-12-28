// Fill out your copyright notice in the Description page of Project Settings.


#include "AshGameplayAbility/Ash_EnemyGameplayAbility.h"

#include "Character/Ash_EnemyCharacter.h"
#include "Character/Ash_PlayerCharacter.h"
#include "Component/CombatComponent/EnemyCombatComponent.h"


AAsh_EnemyCharacter* UAsh_EnemyGameplayAbility::GetEnemyCharacterFromActorInfo()
{
	if (!CachedEnemyCharacter.IsValid())
	{
		if (!CurrentActorInfo)
		{
			return nullptr;
		}

		CachedEnemyCharacter = Cast<AAsh_EnemyCharacter>(
			CurrentActorInfo->AvatarActor.Get());
	}

	return CachedEnemyCharacter.Get();
}

UEnemyCombatComponent* UAsh_EnemyGameplayAbility::GetEnemyCombatComponent()
{
	AAsh_EnemyCharacter* EnemyCharacter =
		GetEnemyCharacterFromActorInfo();

	if (!EnemyCharacter)
	{
		return nullptr;
	}

	return Cast<UEnemyCombatComponent>(
		EnemyCharacter->GetPawnCombatComponent());
}
