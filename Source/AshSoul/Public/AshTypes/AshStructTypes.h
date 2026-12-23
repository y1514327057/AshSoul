// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AshStructTypes.generated.h"

class UAshPlayerLinkedAnimLayer;

USTRUCT(BlueprintType)
struct FAshPlayerWeaponData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|AnimLayer")
	TSubclassOf<UAshPlayerLinkedAnimLayer> WeaponAnimLayerToLink;
	
	
};
