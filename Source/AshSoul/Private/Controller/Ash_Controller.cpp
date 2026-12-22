// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/Ash_Controller.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Character.h"
#include "AbilitySystemComponent.h"
#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AshTags/AshTags.h"
#include "AshTags/InputTags.h"
#include "Character/Ash_BaseCharacter.h"
#include "Component/AshInputComponent.h"


class UEnhancedInputLocalPlayerSubsystem;

AAsh_Controller::AAsh_Controller()
{
	//开启网络复制
	bReplicates = true;
}

void AAsh_Controller::BeginPlay()
{
	Super::BeginPlay();
}

void AAsh_Controller::SetupInputComponent()
{
	Super::SetupInputComponent();

	checkf(InputComponent, TEXT("InputComponent is null"));
	class ULocalPlayer* LocalPlayer = GetLocalPlayer();
	checkf(LocalPlayer, TEXT("LocalPlayer is null"));
	UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem<
		UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	check(EnhancedInputLocalPlayerSubsystem);

	EnhancedInputLocalPlayerSubsystem->AddMappingContext(InputConfigData->InputMappingContext, 0);
	UAshInputComponent* AshInputComponent =
		CastChecked<UAshInputComponent>(InputComponent);

	checkf(
		AshInputComponent,
		TEXT("InputComponent is not UAshInputComponent")
	);
	AshInputComponent->BindNativeInputAction(InputConfigData, AshSoulInputTags::Input_Move, ETriggerEvent::Triggered,
	                                         this, &ThisClass::Input_Move);
	AshInputComponent->BindNativeInputAction(InputConfigData, AshSoulInputTags::Input_Look, ETriggerEvent::Triggered,
	                                         this, &ThisClass::Input_Look);

	AshInputComponent->BindAbilityInputAction(InputConfigData, this, &ThisClass::AbilityInputPressed,
	                                          &ThisClass::AbilityInputReleased);
}

void AAsh_Controller::Input_Jump()
{
	if (ACharacter* OwningCharacter = GetCharacter())
	{
		OwningCharacter->Jump();
	}
}

void AAsh_Controller::Input_Move(const FInputActionValue& InputValue)
{
	const FVector2D InputAxisValue = InputValue.Get<FVector2D>();
	const FRotator ControlPlayerRotation = GetControlRotation();
	const FRotator YawRotation(0.f, ControlPlayerRotation.Yaw, 0.f);

	const FVector ForwardDirection =
		FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	const FVector RightDirection =
		FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	APawn* ControlledPawn = GetPawn();

	if (ControlledPawn)
	{
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisValue.Y);
		ControlledPawn->AddMovementInput(RightDirection, InputAxisValue.X);
	}
}

void AAsh_Controller::Input_Look(const FInputActionValue& InputValue)
{
	const FVector2D InputAxisValue = InputValue.Get<FVector2D>();
	AddYawInput(InputAxisValue.X);
	AddPitchInput(InputAxisValue.Y);
}

void AAsh_Controller::AbilityInputPressed(FGameplayTag InputTag)
{
	AAsh_BaseCharacter* AshCharacter =
		Cast<AAsh_BaseCharacter>(GetPawn());
	if (!AshCharacter)
	{
		return;
	}
	UAsh_AbilitySystemComponent* ASC =
		Cast<UAsh_AbilitySystemComponent>(
			AshCharacter->GetAbilitySystemComponent());

	if (!ASC)
	{
		return;
	}
	ASC->AbilityInputTagPressed(InputTag);
}

void AAsh_Controller::AbilityInputReleased(FGameplayTag InputTag)
{
	AAsh_BaseCharacter* AshCharacter =
	Cast<AAsh_BaseCharacter>(GetPawn());
	if (!AshCharacter)
	{
		return;
	}
	UAsh_AbilitySystemComponent* ASC =
		Cast<UAsh_AbilitySystemComponent>(
			AshCharacter->GetAbilitySystemComponent());

	if (!ASC)
	{
		return;
	}
	ASC->AbilityInputTagReleased(InputTag);
}
