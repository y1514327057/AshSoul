// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/AshBaseAnimInstance.h"

#include "Character/Ash_BaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"


void UAshBaseAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	//获取当前角色实例
	OwningCharacter = Cast<AAsh_BaseCharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();
	}
	
}

void UAshBaseAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);

	if (!OwningCharacter || !OwningMovementComponent)return;

	GroundSpeed = OwningCharacter->GetVelocity().Size2D();
	
	bIsMoving = OwningMovementComponent->GetCurrentAcceleration().Size2D() > 0.f;
}
