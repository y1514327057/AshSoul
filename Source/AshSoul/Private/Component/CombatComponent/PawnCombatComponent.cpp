// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/CombatComponent/PawnCombatComponent.h"

#include "Components/BoxComponent.h"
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

	check(InWeaponToRegister);

	// 武器命中时，调用当前战斗组件的处理函数。
	InWeaponToRegister->OnWeaponHitTarget.BindUObject(
		this,
		&UPawnCombatComponent::OnHitTargetActor);

	// 武器离开目标时，调用对应处理函数。
	InWeaponToRegister->OnWeaponPulledFromTarget.BindUObject(
		this,
		&UPawnCombatComponent::OnWeaponPulledFromTargetActor);
	
	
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

void UPawnCombatComponent::ToggleWeaponCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
	// 当前只处理装备武器，左右手以后再实现。
	if (ToggleDamageType != EToggleDamageType::CurrentEquippedWeapon)
	{
		return;
	}

	AWeapon* WeaponToToggle = GetCharacterCurrentEquippedWeapon();

	if (!IsValid(WeaponToToggle))
	{
		return;
	}
	//拿到当前武器碰撞箱
	UBoxComponent* CurWeaponCollisionBox = WeaponToToggle->GetBoxComponent();

	if (!IsValid(CurWeaponCollisionBox))
	{
		return;
	}


	if (bShouldEnable)
	{
		CurWeaponCollisionBox->SetCollisionEnabled(
			ECollisionEnabled::QueryOnly);

		// DebugHelper::Print(
		// 	WeaponToToggle->GetName() + TEXT(" collision enabled"),
		// 	FColor::Green);
	}	
	else
	{
		CurWeaponCollisionBox->SetCollisionEnabled(
			ECollisionEnabled::NoCollision);

		// DebugHelper::Print(
		// 	WeaponToToggle->GetName() + TEXT(" collision disabled"),
		// 	FColor::Red);
		
		//离开时
		//Reset比Empty好，因为不用清空堆内存，可重复使用
		OverlappedActors.Reset();
	}
	
}

void UPawnCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	
}

void UPawnCombatComponent::OnWeaponPulledFromTargetActor(AActor* InteractedActor)
{
}
