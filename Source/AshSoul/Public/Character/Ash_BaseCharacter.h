// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Ash_BaseCharacter.generated.h"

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

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	FORCEINLINE UAsh_AttributeSet* GetAttributeSet() const
	{
		return AttributeSet;
	}

	AWeapon* GetCurrentWeapon() const;

	// EquipWeapon()：负责把生成的武器装备到角色身上。
	void EquipWeapon(AWeapon* NewWeapon);
	//拾取武器
	void SetOverlappingPickUp(AWeaponPickUp* NewPickUp);
	//PickUpWeapon()：决定是否拾取、向拾取物发起拾取请求。
	void PickUpWeapon();

protected:
	void GiveStartAbilities();

private:
	//可拾取物品
	UPROPERTY()
	TObjectPtr<AWeaponPickUp> OverlappingPickUp;

	//初始能力激活
	//默认能力
	UPROPERTY(EditDefaultsOnly, Category="Ash|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartAbilities;

	// 当前装备的武器
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ash|Weapon",
		meta=(AllowPrivateAccess="true"))
	TObjectPtr<AWeapon> CurrentWeapon;


	UPROPERTY(EditDefaultsOnly, Category="Ash|Abilities")
	TObjectPtr<UAsh_AbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(EditDefaultsOnly, Category="Ash|Abilities")
	TObjectPtr<UAsh_AttributeSet> AttributeSet;
};
