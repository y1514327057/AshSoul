// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/CombatComponent/PlayerCombatComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "BlueprintGameplayTagLibrary.h"
#include "AshTags/AshTags.h"
#include "DebugHelper/DebugHelper.h"


AWeapon_Player* UPlayerCombatComponent::GetPlayerCurrentWeapon() const
{
	return Cast<AWeapon_Player>(GetCharacterCurrentEquippedWeapon());
}

float UPlayerCombatComponent::GetPlayerCurrentWeaponDamageByLevel(float InLevel) const
{
	return GetPlayerCurrentWeapon()->PlayerWeaponData.WeaponBaseDamage.GetValueAtLevel(InLevel);
}

void UPlayerCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	Super::OnHitTargetActor(HitActor);
	AActor* OwningActor = GetOwner();

	if (!IsValid(OwningActor) || !IsValid(HitActor))
	{
		return;
	}
	if (OverlappedActors.Contains(HitActor))
	{
		return;
	}
	OverlappedActors.AddUnique(HitActor);
	// DebugHelper::Print(
	// 	OwningActor->GetActorNameOrLabel()
	// 	+ TEXT(" hit ")
	// 	+ HitActor->GetActorNameOrLabel(),
	// 	FColor::Green);


	// 准备事件携带的数据。
	FGameplayEventData Payload;
	Payload.Instigator = OwningActor; // 攻击者。
	Payload.Target = HitActor; // 被命中的目标。
	//发送事件
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetOwner(), AshTags::SharedEvents::MeleeHit, Payload);
}

void UPlayerCombatComponent::OnWeaponPulledFromTargetActor(AActor* InteractedActor)
{
	Super::OnWeaponPulledFromTargetActor(InteractedActor);
	AActor* OwningActor = GetOwner();

	if (!IsValid(OwningActor) || !IsValid(InteractedActor))
	{
		return;
	}

	// DebugHelper::Print(
	// 	OwningActor->GetActorNameOrLabel()
	// 		+ TEXT(" left target ")
	// 		+ InteractedActor->GetActorNameOrLabel(),
	// 	FColor::Blue);
}
