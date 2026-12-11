// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponPickUp.generated.h"

class AAsh_BaseCharacter;
class AWeapon;
class USphereComponent;

UCLASS()
class ASHSOUL_API AWeaponPickUp : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWeaponPickUp();
	// 执行拾取
	void PickupWeapon();
protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Pickup")
	TObjectPtr<USphereComponent> PickupSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Pickup")
	TObjectPtr<UStaticMeshComponent> PickupMesh;	
	
	
	// 玩家进入拾取范围
	UFUNCTION()
	void OnSphereBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// 玩家离开拾取范围
	UFUNCTION()
	void OnSphereEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);
	

private:

	// 当前进入范围的角色
	UPROPERTY()
	TObjectPtr<AAsh_BaseCharacter> OverlappingCharacter;

	// 要拾取的武器类
	UPROPERTY(EditDefaultsOnly, Category="Pickup")
	TSubclassOf<AWeapon> WeaponClass;
};
	