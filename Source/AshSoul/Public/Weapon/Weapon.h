// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon.generated.h"

class UBoxComponent;
class UWeaponData;

//定义了一种接收一个 AActor* 参数的 C++ 单播委托类型。然后你用它创建了两个独立的委托
//谁产生事件，通知入口通常就由谁持有
DECLARE_DELEGATE_OneParam(
	FOnTargetInteractedDelegate,
	AActor*
)

UCLASS()
class ASHSOUL_API AWeapon : public AActor
{
	GENERATED_BODY()

public:
	AWeapon();
	//两个委托
	FOnTargetInteractedDelegate OnWeaponHitTarget;
	FOnTargetInteractedDelegate OnWeaponPulledFromTarget;

	UWeaponData* GetWeaponData() const;

	UStaticMeshComponent* GetWeaponMesh() const;

	FORCEINLINE UBoxComponent* GetBoxComponent() const
	{
		return WeaponCollisionBox;
	}

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UBoxComponent> WeaponCollisionBox;

	UFUNCTION()
	void OnWeaponBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	UFUNCTION()
	void OnCollisionBoxEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);
};
