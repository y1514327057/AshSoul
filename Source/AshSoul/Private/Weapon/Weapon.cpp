// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Weapon.h"

#include "Components/BoxComponent.h"
#include "DebugHelper/DebugHelper.h"


// Sets default values
AWeapon::AWeapon()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	//关闭碰撞，否则会和角色Mesh发生挤压
	WeaponMesh->SetCollisionProfileName(TEXT("NoCollision"));
	WeaponMesh->SetSimulatePhysics(false);
	SetRootComponent(WeaponMesh);
	WeaponCollisionBox = CreateDefaultSubobject<UBoxComponent>("BoxComponent");
	WeaponCollisionBox->SetupAttachment(WeaponMesh);
	//WeaponCollisionBox->SetBoxExtent(FVector(20.f));
	WeaponCollisionBox->SetBoxExtent(FVector(20.f));
	WeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	//碰撞函数逻辑
	//绑定武器碰撞箱的重叠事件。
	//AddUniqueDynamic	绑定动态委托，避免重复绑定
	WeaponCollisionBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &AWeapon::OnWeaponBeginOverlap);
	WeaponCollisionBox->OnComponentEndOverlap.AddUniqueDynamic(
		this,
		&AWeapon::OnCollisionBoxEndOverlap
	);
}


UStaticMeshComponent* AWeapon::GetWeaponMesh() const
{
	return WeaponMesh;
}

void AWeapon::OnWeaponBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                   const FHitResult& SweepResult)
{
	APawn* WeaponOwningPawn = GetInstigator<APawn>();
	checkf(
		WeaponOwningPawn,
		TEXT("Forgot to assign an instigator as the owning pawn of the weapon: %s"),
		*GetName()
	);
	if (APawn* HitPawn = Cast<APawn>(OtherActor))
	{
		if (WeaponOwningPawn != HitPawn)
		{
			// 武器开始与其他 Pawn 重叠
			//ExecuteIfBound如果这个委托已经绑定了处理函数，就调用它
			OnWeaponHitTarget.ExecuteIfBound(OtherActor);
		}
	}
}

void AWeapon::OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	APawn* WeaponOwningPawn = GetInstigator<APawn>();
	checkf(
		WeaponOwningPawn,
		TEXT("Forgot to assign an instigator as the owning pawn of the weapon: %s"),
		*GetName()
	);
	if (APawn* HitPawn = Cast<APawn>(OtherActor))
	{
		if (WeaponOwningPawn != HitPawn)
		{
			// 武器离开了其他 Pawn 的碰撞范围
			OnWeaponPulledFromTarget.ExecuteIfBound(OtherActor);
		}
	}
}
