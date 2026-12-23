// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Weapon_Player.h"


// Sets default values
AWeapon_Player::AWeapon_Player()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AWeapon_Player::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWeapon_Player::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

