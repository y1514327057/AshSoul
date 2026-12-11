// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/AshCharacterAnimInstance.h"
#include "AshPlayerAnimInstance.generated.h"

class AAsh_PlayerCharacter;
/**
 * 
 */
UCLASS()
class ASHSOUL_API UAshPlayerAnimInstance : public UAshCharacterAnimInstance
{
	GENERATED_BODY()

public:
	//动画实例初始化时执行一次
	virtual void NativeInitializeAnimation() override;
	//动画更新阶段持续执行，线程安全的更新
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

protected:
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere,Category="Anim|PlayerCharacter")	
	TObjectPtr<AAsh_PlayerCharacter>OwningPlayer;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere,Category="Anim|PlayerCharacter")	
	bool bShouldRelaxed;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere,Category="Anim|PlayerCharacter")	
	float EnterRelaxThreshold=5.f;
	
	float IdleTime;
};
