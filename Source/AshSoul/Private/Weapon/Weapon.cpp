// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Weapon.h"

#include "Components/BoxComponent.h"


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
}

UWeaponData* AWeapon::GetWeaponData() const
{
	return WeaponData;
}

UStaticMeshComponent* AWeapon::GetWeaponMesh() const
{
	return WeaponMesh;
}
