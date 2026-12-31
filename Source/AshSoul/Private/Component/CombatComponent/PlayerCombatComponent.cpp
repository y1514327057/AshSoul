// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/CombatComponent/PlayerCombatComponent.h"

#include "DebugHelper/DebugHelper.h"


void UPlayerCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	Super::OnHitTargetActor(HitActor);
	AActor* OwningActor = GetOwner();

	if (!IsValid(OwningActor) || !IsValid(HitActor))
	{
		return;
	}

	// DebugHelper::Print(
	// 	OwningActor->GetActorNameOrLabel()
	// 	+ TEXT(" hit ")
	// 	+ HitActor->GetActorNameOrLabel(),
	// 	FColor::Green);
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
