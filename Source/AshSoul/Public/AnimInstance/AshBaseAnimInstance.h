// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "AshBaseAnimInstance.generated.h"

class UCharacterMovementComponent;
class AAsh_BaseCharacter;
/**
 * 
 */
UCLASS()
class ASHSOUL_API UAshBaseAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	//动画实例初始化时执行一次
	virtual void NativeInitializeAnimation() override;
	//动画更新阶段持续执行，线程安全的更新
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

protected:
	UPROPERTY()
	TObjectPtr<AAsh_BaseCharacter>OwningCharacter;
	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent>OwningMovementComponent;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	float GroundSpeed;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	bool bIsMoving;
};
