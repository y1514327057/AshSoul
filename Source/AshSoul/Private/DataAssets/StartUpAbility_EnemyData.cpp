// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpAbility_EnemyData.h"

#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AshGameplayAbility/Ash_EnemyGameplayAbility.h"

void UStartUpAbility_EnemyData::GiveToAbilitySystemComponent(TObjectPtr<UAsh_AbilitySystemComponent> ASCToGive,
                                                             int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(ASCToGive, ApplyLevel);
	if (EnemyAbilities.IsEmpty())return;
	for (const auto& EnemyAbility : EnemyAbilities)
	{
		if (!EnemyAbility)
		{
			continue;
		}
		FGameplayAbilitySpec AbilitySpec(EnemyAbility);
		AbilitySpec.SourceObject = ASCToGive->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		ASCToGive->GiveAbility(AbilitySpec);
	}
	
}
