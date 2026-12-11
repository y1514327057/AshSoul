// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "WeaponData.generated.h"

UENUM(BlueprintType)
enum class EWeaponType: uint8
{
	Sword,
	GreatSword,
};

UCLASS()
class ASHSOUL_API UWeaponData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TArray<TObjectPtr<UAnimMontage>> LightAttackMontages;

	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TArray<TObjectPtr<UAnimMontage>> HeavyAttackMontages;

	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TObjectPtr<UAnimMontage> ChargedAttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float BaseDamage = 20.f;

	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float StaminaCost = 15.f;
};
