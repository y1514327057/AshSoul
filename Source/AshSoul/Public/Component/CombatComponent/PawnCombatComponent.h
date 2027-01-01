// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "PawnExtensionComponentBase.h"
#include "PawnCombatComponent.generated.h"


struct FGameplayTag;
class AWeapon;

UENUM(BlueprintType)
enum EToggleDamageType
{
	CurrentEquippedWeapon, // 当前装备武器的碰撞
	LeftHand, // 左手攻击的碰撞
	RightHand, // 右手攻击的碰撞
};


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
	
	//碰撞转换
	UFUNCTION(BlueprintCallable, Category = "Ash|Combat")
	void ToggleWeaponCollision(bool bShouldEnable,
	                           EToggleDamageType ToggleDamageType = EToggleDamageType::CurrentEquippedWeapon);
	// 武器接触目标时调用。
	virtual void OnHitTargetActor(AActor* HitActor);

	// 武器离开目标时调用。
	virtual void OnWeaponPulledFromTargetActor(AActor* InteractedActor);

	// 记录本次攻击已经命中的目标，避免重复处理。
	UPROPERTY(Transient)
	TArray<AActor*> OverlappedActors;

private:
	UPROPERTY(Transient)
	TMap<FGameplayTag, TObjectPtr<AWeapon>> CharacterCarriedWeaponMap;
};
