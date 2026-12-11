// Fill out your copyright notice in the Description page of Project Settings.


#include "PickUp/WeaponPickUp.h"

#include "Character/Ash_BaseCharacter.h"
#include "Components/SphereComponent.h"
#include "Weapon/Weapon.h"

// Sets default values
AWeaponPickUp::AWeaponPickUp()
{
	//例如游戏运行在 60 FPS，那么每秒大约执行 60 次。
	// 但是我们的拾取物不需要每帧检测玩家，而是使用 Overlap 事件检测，因此关闭 Tick，减少不必要的开销。
	PrimaryActorTick.bCanEverTick = false;

	// 创建碰撞范围
	PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
	RootComponent = PickupSphere;

	PickupSphere->SetSphereRadius(150.f);

	PickupSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PickupSphere->SetCollisionObjectType(ECC_WorldDynamic);
	PickupSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	PickupSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
	PickupMesh->SetupAttachment(RootComponent);
	PickupMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 绑定重叠事件
	PickupSphere->OnComponentBeginOverlap.AddDynamic(
		this, &AWeaponPickUp::OnSphereBeginOverlap
	);

	PickupSphere->OnComponentEndOverlap.AddDynamic(
		this, &AWeaponPickUp::OnSphereEndOverlap
	);
}

void AWeaponPickUp::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                         UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                         const FHitResult& SweepResult)
{
	AAsh_BaseCharacter* AshCharacter = Cast<AAsh_BaseCharacter>(OtherActor);

	if (AshCharacter)
	{
		OverlappingCharacter = AshCharacter;
		GEngine->AddOnScreenDebugMessage(
			-1,
			3.0f,
			FColor::Green,
			TEXT("Player Enter Pickup Range"));
		AshCharacter->SetOverlappingPickUp(this);
	}
}

void AWeaponPickUp::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AAsh_BaseCharacter* AshCharacter = Cast<AAsh_BaseCharacter>(OtherActor);
	if (AshCharacter && AshCharacter == OverlappingCharacter)
	{
		OverlappingCharacter = nullptr;

		GEngine->AddOnScreenDebugMessage(
			-1,
			3.0f,
			FColor::Red,
			TEXT("Player Leave Pickup Range")
		);

		AshCharacter->SetOverlappingPickUp(nullptr);
	}
}

void AWeaponPickUp::PickupWeapon()
{
	UE_LOG(LogTemp, Warning, TEXT("PickUp: PickupWeapon Called"));
	//武器拾取
	if (!IsValid(WeaponClass))
	{
		UE_LOG(LogTemp, Error, TEXT("PickUp: WeaponClass Invalid"));
		return;
	}

	if (!IsValid(OverlappingCharacter))
	{
		UE_LOG(LogTemp, Error, TEXT("PickUp: OverlappingCharacter Invalid"));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("PickUp: WeaponClass and Character Valid"));
	AWeapon* SpawnedWeapon = GetWorld()->SpawnActor<AWeapon>(
		WeaponClass,
		GetActorTransform());
	if (!IsValid(SpawnedWeapon))
	{
		UE_LOG(LogTemp, Error, TEXT("PickUp: SpawnActor Failed"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("PickUp: SpawnWeapon Success"));

	OverlappingCharacter->EquipWeapon(SpawnedWeapon);

	UE_LOG(LogTemp, Warning, TEXT("PickUp: EquipWeapon Called"));

	Destroy();

	UE_LOG(LogTemp, Warning, TEXT("PickUp: Destroy Called"));
}
