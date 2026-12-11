// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Ash_Controller.generated.h"

class UInputConfigData;
class AWeaponPickUp;
struct FGameplayTag;
struct FInputActionValue;
class UInputAction;
class UInputMappingContext;
/**
 * 
 */
UCLASS()
class ASHSOUL_API AAsh_Controller : public APlayerController
{
	GENERATED_BODY()

public:
	AAsh_Controller();
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="InputComponentData", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UInputConfigData> InputConfigData;


#pragma region
	void Input_Jump();
	void Input_Move(const FInputActionValue& InputValue);
	void Input_Look(const FInputActionValue& InputValue);
#pragma endregion
	
	// void Input_Heal();
	// void Input_Attack();
	// void Input_Dodge();
	// void ActiveAbility(const FGameplayTag& AbilityTag) const;
	//
	// void Input_PickUp();
};
