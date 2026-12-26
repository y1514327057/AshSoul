// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ash_GameplayAbility.h"
#include "Ash_Player_GameplayAbility.generated.h"

class UPlayerCombatComponent;
class UAsh_AbilitySystemComponent;
class AAsh_PlayerCharacter;
/**
 * 
 */
UCLASS()
class ASHSOUL_API UAsh_Player_GameplayAbility : public UAsh_GameplayAbility
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category="Ability")
	AAsh_PlayerCharacter* GetAsh_PlayerCharacter();
	UFUNCTION(BlueprintPure, Category="Ability")
	AAsh_Controller* GetAsh_PlayerController();
	UFUNCTION(BlueprintPure, Category="Ability")
	UPlayerCombatComponent* GetPlayerCombatComponent();

		
private:
	TWeakObjectPtr<AAsh_PlayerCharacter> CachedPlayerCharacter;
	TWeakObjectPtr<AAsh_Controller> CachedPlayerController;
	
	
};
  