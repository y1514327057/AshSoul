// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PawnCombatComponent.h"
#include "Weapon/Weapon_Player.h"
#include "PlayerCombatComponent.generated.h"


class AWeapon_Player;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ASHSOUL_API UPlayerCombatComponent : public UPawnCombatComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Ash|Combat")
	AWeapon_Player* GetPlayerCarriedWeaponByTag(FGameplayTag InWeaponTag) const
	{
		return Cast<AWeapon_Player>(GetCharacterCarriedWeaponByTag(InWeaponTag));
	};
	
	UFUNCTION(BlueprintCallable, Category="Ash|Combat")
	AWeapon_Player* GetPlayerCurrentWeapon() const;
	
	UFUNCTION(BlueprintCallable, Category="Ash|Combat")
	float GetPlayerCurrentWeaponDamageByLevel(float InLevel) const;
	
	
	
	virtual void OnHitTargetActor(AActor* HitActor) override;
	virtual void OnWeaponPulledFromTargetActor(AActor* InteractedActor) override;
};
