// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Weapon_Player.h"


void AWeapon_Player::AssignGrantedAbilitySpecHandle(const TArray<FGameplayAbilitySpecHandle>& InGrantedAbilitiesHandles)
{
	this->GrantedAbilitiesHandles = InGrantedAbilitiesHandles;
}

TArray<FGameplayAbilitySpecHandle> AWeapon_Player::GetGrantedAbilities()
{
	return GrantedAbilitiesHandles;
}
