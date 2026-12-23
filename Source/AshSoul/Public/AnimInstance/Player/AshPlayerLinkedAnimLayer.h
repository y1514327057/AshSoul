// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/AshBaseAnimInstance.h"
#include "AshPlayerLinkedAnimLayer.generated.h"

/**
 * 
 */

class UAshPlayerAnimInstance;
//作为不同武器动画层的公共 C++ 基类，提供这些层需要的公共功能
UCLASS()
class ASHSOUL_API UAshPlayerLinkedAnimLayer : public UAshBaseAnimInstance
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure,meta=(BlueprintThreadSafe))
	UAshPlayerAnimInstance* GetAshPlayerLinkedAnimLayer() const;
};
