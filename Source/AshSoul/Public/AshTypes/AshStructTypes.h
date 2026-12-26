// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "GameplayTagContainer.h"
#include "AshGameplayAbility/Ash_GameplayAbility.h"

#include "AshStructTypes.generated.h"

class UInputMappingContext;
class UAshPlayerLinkedAnimLayer;

USTRUCT(BlueprintType)
struct FAshPlayerAbilitySet
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="Input,Player.Ability"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UAsh_GameplayAbility> AbilityToGrant;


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
	TArray<FAshPlayerAbilitySet> DefaultWeaponAbilities;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Abilities")
	UInputMappingContext* WeaponInputMappingContext;
};
