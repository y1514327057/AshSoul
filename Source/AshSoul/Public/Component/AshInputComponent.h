// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "GameplayTagContainer.h"
#include "DataAssets/InputConfigData.h"
#include "AshInputComponent.generated.h"


struct FGameplayTag;
class UInputConfigData;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ASHSOUL_API UAshInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	template <class UserObject, typename CallbackFunc>
	void BindNativeInputAction(const TObjectPtr<UInputConfigData> InputConfigData, const FGameplayTag InputTag,
	                           ETriggerEvent TriggerEvent, UserObject* ContextObject, const CallbackFunc Callback)
	{
		checkf(InputConfigData, TEXT("InputConfig is null"));

		if (TObjectPtr<UInputAction> InputAction = InputConfigData->FindNativeInputAction(InputTag))
		{
			BindAction(InputAction, TriggerEvent, ContextObject, Callback);
		}
	}

	template <class UserObject, typename CallbackFunc>
	void BindAbilityInputAction(const TObjectPtr<UInputConfigData> InputConfigData, const FGameplayTag InputTag,
	                            ETriggerEvent TriggerEvent, UserObject* ContextObject,
	                            const CallbackFunc InputPressedCallback, const CallbackFunc InputReleaseCallback)
	{
		checkf(InputConfigData, TEXT("InputConfig is null"));
		for (const auto& InputAction : InputConfigData->AbilityInputActions)
		{
			if (!InputAction.IsValid())continue;
			BindAction(InputAction.InputAction, ETriggerEvent::Started, ContextObject, InputPressedCallback,
			           InputAction.InputTag);
			BindAction(InputAction.InputAction, ETriggerEvent::Completed, ContextObject, InputAction.InputTag,
					   InputPressedCallback);
		}
	}
};
