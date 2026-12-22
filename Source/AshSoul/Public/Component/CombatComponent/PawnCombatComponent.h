// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "PawnExtensionComponentBase.h"
#include "PawnCombatComponent.generated.h"


struct FGameplayTag;
class AWeapon;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ASHSOUL_API UPawnCombatComponent : public UPawnExtensionComponentBase
{
	GENERATED_BODY()

public:
	// 登记已经生成的武器
	UFUNCTION(BlueprintCallable, Category = "Ash|Combat")
	void RegisterSpawnedWeapon(
		FGameplayTag InWeaponTagToRegister,
		AWeapon* InWeaponToRegister, bool bRegisterAsEquippedWeapon);


	// 根据 Tag 查找角色携带的武器
	UFUNCTION(BlueprintCallable, Category = "Ash|Combat")
	AWeapon* GetCharacterCarriedWeaponByTag(
		FGameplayTag InWeaponTagToGet
	) const;

	// 当前装备武器的标识
	UPROPERTY(BlueprintReadWrite, Category = "Ash|Combat")
	FGameplayTag CurrentEquippedWeaponTag;

	// 获取当前装备的武器
	UFUNCTION(BlueprintCallable, Category = "Ash|Combat")
	AWeapon* GetCharacterCurrentEquippedWeapon() const;

private:
	UPROPERTY(Transient)
	TMap<FGameplayTag, TObjectPtr<AWeapon>> CharacterCarriedWeaponMap;
};
