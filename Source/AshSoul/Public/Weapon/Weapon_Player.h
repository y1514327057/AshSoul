// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon.h"
#include "AshTypes/AshStructTypes.h"
#include "Weapon_Player.generated.h"

UCLASS()
class ASHSOUL_API AWeapon_Player : public AWeapon
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="WeaponData")
	FAshPlayerWeaponData PlayerWeaponData;

	UFUNCTION(BlueprintCallable)
	void AssignGrantedAbilitySpecHandle(const TArray<FGameplayAbilitySpecHandle>& InGrantedAbilitiesHandles);

	UFUNCTION(BlueprintPure)
	TArray<FGameplayAbilitySpecHandle> GetGrantedAbilities();

private:
	TArray<FGameplayAbilitySpecHandle> GrantedAbilitiesHandles;
};
