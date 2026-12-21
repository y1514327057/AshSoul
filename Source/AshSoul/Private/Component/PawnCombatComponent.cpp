// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/CombatComponent/PawnCombatComponent.h"
#include "Weapon/Weapon.h"
#include "DebugHelper/DebugHelper.h"


void UPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, AWeapon* InWeaponToRegister,
                                                 bool bRegisterAsEquippedWeapon)
{
	//检查是否 重复登记
	checkf(
		!CharacterCarriedWeaponMap.Contains(InWeaponTagToRegister),
		TEXT("A weapon with tag %s has already been registered."),
		*InWeaponTagToRegister.ToString()
	);
	//检查是否有效
	check(InWeaponToRegister);
	// TMap 中，两者都可以添加键值对。区别主要在于 Emplace() 可以利用传入的参数直接构造容器元素，某些情况下减少临时对象或拷贝。 
	CharacterCarriedWeaponMap.Emplace(
		InWeaponTagToRegister,
		InWeaponToRegister
	);

	if (bRegisterAsEquippedWeapon)
	{
		CurrentEquippedWeaponTag = InWeaponTagToRegister;
	}
	const FString WeaponString = FString::Printf(
		TEXT("A weapon named: %s has been registered using the tag %s"),
		*InWeaponToRegister->GetName(),
		*InWeaponTagToRegister.ToString()
	);
	DebugHelper::Print(WeaponString);
}

AWeapon* UPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const
{
	if (const auto* FoundWeapon =
		CharacterCarriedWeaponMap.Find(InWeaponTagToGet))
	{
		return FoundWeapon->Get();
	}

	return nullptr;
}

AWeapon* UPawnCombatComponent::GetCharacterCurrentEquippedWeapon() const
{
	if (!CurrentEquippedWeaponTag.IsValid())
	{
		return nullptr;
	}

	return GetCharacterCarriedWeaponByTag(CurrentEquippedWeaponTag);
}
