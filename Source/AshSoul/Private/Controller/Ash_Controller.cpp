// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/Ash_Controller.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Character.h"
#include "AbilitySystemComponent.h"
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
	// UEnhancedInputComponent* EnhancedInputComponent =
	// 	CastChecked<UEnhancedInputComponent>(InputComponent);
	// EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	// EnhancedInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);
	// EnhancedInputComponent->BindAction(IA_Jump, ETriggerEvent::Started, this, &ThisClass::Input_Jump);
	//
	// EnhancedInputComponent->BindAction(IA_PickUp, ETriggerEvent::Started, this, &ThisClass::Input_PickUp);
	//
	// //默认能力
	// EnhancedInputComponent->BindAction(IA_Heal, ETriggerEvent::Started, this, &ThisClass::Input_Heal);
	// EnhancedInputComponent->BindAction(IA_Attack, ETriggerEvent::Started, this, &ThisClass::Input_Attack);
	// EnhancedInputComponent->BindAction(IA_Dodge, ETriggerEvent::Started, this, &ThisClass::Input_Dodge);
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

// void AAsh_Controller::Input_Heal()
// {
// 	ActiveAbility(AshTags::Abilities::Heal);
// }
//
// void AAsh_Controller::Input_Attack()
// {
// 	ActiveAbility(AshTags::Abilities::Attack);
// }

// void AAsh_Controller::Input_Dodge()
// {
// 	ActiveAbility(AshTags::Abilities::Dodge);
// }
//
// void AAsh_Controller::ActiveAbility(const FGameplayTag& AbilityTag) const
// {
// 	// IAbilitySystemInterface* ASI =
// 	// 	Cast<IAbilitySystemInterface>(Pawn);
// 	//
// 	// if (!ASI) return;
// 	//
// 	// UAbilitySystemComponent* ASC =
// 	// 	ASI->GetAbilitySystemComponent();
// 	UAbilitySystemComponent* Asc =
// 		UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
// 	if (!IsValid(Asc))return;
// 	Asc->TryActivateAbilitiesByTag(AbilityTag.GetSingleTagContainer());
// }
//
// void AAsh_Controller::Input_PickUp()
// {
// 	GEngine->AddOnScreenDebugMessage(
// 		-1, 3.0f, FColor::Green, TEXT("E Pressed!")
// 	);
// 	//交互逻辑
// 	AAsh_BaseCharacter* AshCharacter =
// 		Cast<AAsh_BaseCharacter>(GetPawn());
//
// 	if (AshCharacter)
// 	{
// 		AshCharacter->PickUpWeapon();
// 	}
// }
