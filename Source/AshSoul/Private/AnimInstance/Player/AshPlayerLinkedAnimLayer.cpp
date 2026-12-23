// Fill out your copyright notice in the Description page of Project Settings.


#include  "AnimInstance/Player/AshPlayerLinkedAnimLayer.h"

#include "AnimInstance/Player/AshPlayerAnimInstance.h"

UAshPlayerAnimInstance* UAshPlayerLinkedAnimLayer::GetAshPlayerLinkedAnimLayer() const
{
	return Cast<UAshPlayerAnimInstance>(GetOwningComponent()->GetAnimInstance());
}
