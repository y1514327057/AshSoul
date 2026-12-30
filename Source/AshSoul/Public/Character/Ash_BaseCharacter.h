// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Interfaces/PawnInterface.h"
#include "Ash_BaseCharacter.generated.h"

class UPawnCombatComponent;
class UStartUpAbilityData;
class UAsh_AbilitySystemComponent;
class UAsh_AttributeSet;
class AWeaponPickUp;
class AWeapon;
enum class EGameplayEffectReplicationMode : uint8;

UCLASS(Abstract)
class ASHSOUL_API AAsh_BaseCharacter : public ACharacter, public IAbilitySystemInterface, public IPawnInterface
{
	GENERATED_BODY()

public:
	AAsh_BaseCharacter();
	//让子类重写
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const;
	virtual UAsh_AttributeSet* GetAttributeSet() const;

	AWeapon* GetCurrentWeapon() const;


	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;

protected:
	TSoftObjectPtr<UStartUpAbilityData> GetStartAbilityData()
	{
		return CharacterStartUpData;
	}

private:
	//创建玩家和敌人都需要的数据DataAsset
	//这里配置的是 初始能力
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="CharacterData", meta=(AllowPrivateAccess="true"))
	TSoftObjectPtr<UStartUpAbilityData> CharacterStartUpData;
};
