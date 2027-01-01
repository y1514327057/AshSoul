// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "GameplayTagContainer.h"
#include "AshGameplayAbility/Ash_Player_GameplayAbility.h"

#include "AshStructTypes.generated.h"

class UInputMappingContext;
class UAshPlayerLinkedAnimLayer;

USTRUCT(BlueprintType)
struct FAshInputAbilityBinding
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="Input,Player.Ability"))
	FGameplayTag InputTag;

	// 玩家输入只绑定玩家能力；蓝图能力的父类链也必须继承 UAsh_Player_GameplayAbility。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UAsh_Player_GameplayAbility> AbilityToGrant;


	bool IsValid() const
	{
		return InputTag.IsValid() && AbilityToGrant;
	}
};


USTRUCT(BlueprintType)
struct FAshPlayerWeaponData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|AnimLayer")
	TSubclassOf<UAshPlayerLinkedAnimLayer> WeaponAnimLayerToLink;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Abilities")
	TArray<FAshInputAbilityBinding> DefaultWeaponAbilities;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Abilities")
	UInputMappingContext* WeaponInputMappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FScalableFloat WeaponBaseDamage;
};
