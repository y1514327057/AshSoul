// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Ash_BaseCharacter.h"

#include "AbilitySystemComponent.h"
#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AttributeSet/Ash_AttributeSet.h"
#include "PickUp/WeaponPickUp.h"
#include "Weapon/Weapon.h"


// Sets default values
AAsh_BaseCharacter::AAsh_BaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	AbilitySystemComponent = CreateDefaultSubobject<UAsh_AbilitySystemComponent>("AbilitySystemComponent");
	AttributeSet = CreateDefaultSubobject<UAsh_AttributeSet>("AttributeSet");
}

UAbilitySystemComponent* AAsh_BaseCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

AWeapon* AAsh_BaseCharacter::GetCurrentWeapon() const
{
	return CurrentWeapon;
}

void AAsh_BaseCharacter::EquipWeapon(AWeapon* NewWeapon)
{
	UE_LOG(LogTemp, Warning, TEXT("Character: EquipWeapon Called"));

	if (!IsValid(NewWeapon))
	{
		UE_LOG(LogTemp, Error, TEXT("Equip: NewWeapon Invalid"));
		return;
	}

	const bool bAttached = NewWeapon->AttachToComponent(
		GetMesh(),
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		FName("HandGrip_R")
	);

	if (!bAttached)
	{
		UE_LOG(LogTemp, Error, TEXT("Equip: Attach Failed"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Equip: Attach Success"));

	NewWeapon->SetOwner(this);
	CurrentWeapon = NewWeapon;
	NewWeapon->SetActorEnableCollision(false);

	UE_LOG(LogTemp, Warning, TEXT("Equip: Weapon Equipped Successfully"));
}

void AAsh_BaseCharacter::SetOverlappingPickUp(AWeaponPickUp* NewPickUp)
{
	OverlappingPickUp = NewPickUp;
}

void AAsh_BaseCharacter::PickUpWeapon()
{
	UE_LOG(LogTemp, Warning, TEXT("Character: PickUpWeapon Called"));
	//装备武器
	//放入背包
	if (!IsValid(OverlappingPickUp))
	{
		UE_LOG(LogTemp, Warning, TEXT("Character: OverlappingPickUp is Invalid"));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Character: OverlappingPickUp Valid"));
	OverlappingPickUp->PickupWeapon();
}

void AAsh_BaseCharacter::GiveStartAbilities()
{
	if (!GetAbilitySystemComponent())return;
	for (auto& Ability : StartAbilities)
	{
		FGameplayAbilitySpec GameplayAbilitySpec = FGameplayAbilitySpec(Ability);
		GetAbilitySystemComponent()->GiveAbility(GameplayAbilitySpec);
	}
}
