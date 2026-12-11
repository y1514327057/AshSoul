// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/Player/AshPlayerAnimInstance.h"

#include "Character/Ash_PlayerCharacter.h"


void UAshPlayerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	if (OwningCharacter)
	{
		OwningCharacter = Cast<AAsh_PlayerCharacter>(OwningCharacter);
	}
}

void UAshPlayerAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
	if (bIsMoving)
	{
		IdleTime = 0.f;
		bShouldRelaxed = false;
	}
	else
	{
		IdleTime += DeltaSeconds;
		bShouldRelaxed = (IdleTime >= EnterRelaxThreshold);
	}
}
