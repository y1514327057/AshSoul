// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ash_BaseCharacter.h"
#include "Ash_EnemyCharacter.generated.h"

UCLASS()
class ASHSOUL_API AAsh_EnemyCharacter : public AAsh_BaseCharacter
{
	GENERATED_BODY()

public:

	AAsh_EnemyCharacter();
protected:	

	virtual void BeginPlay() override;

};
