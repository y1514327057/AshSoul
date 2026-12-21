// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Ash_BaseCharacter.generated.h"

class UPawnCombatComponent;
class UStartUpAbilityData;
class UAsh_AbilitySystemComponent;
class UAsh_AttributeSet;
class AWeaponPickUp;
class AWeapon;
enum class EGameplayEffectReplicationMode : uint8;

UCLASS(Abstract)
class ASHSOUL_API AAsh_BaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AAsh_BaseCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const;
	virtual UAsh_AttributeSet* GetAttributeSet() const;
	AWeapon* GetCurrentWeapon() const;

	virtual UPawnCombatComponent* GetPawnCombatComponent() const;

protected:
	void GiveStartAbilities();

	TSoftObjectPtr<UStartUpAbilityData> GetStartAbilityData()
	{
		return CharacterStartUpData;
	}

private:
	//初始能力激活
	//默认能力
	UPROPERTY(EditDefaultsOnly, Category="Ash|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartAbilities;

	// 当前装备的武器
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ash|Weapon",
		meta=(AllowPrivateAccess="true"))
	TObjectPtr<AWeapon> CurrentWeapon;

	//创建玩家和敌人都需要的数据DataAsset
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="CharacterData", meta=(AllowPrivateAccess="true"))
	TSoftObjectPtr<UStartUpAbilityData> CharacterStartUpData;
};
