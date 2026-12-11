// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "InputConfigData.generated.h"


class UInputMappingContext;
class UInputAction;

USTRUCT(BlueprintType)
struct FAshInputActionConfig
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="InputTag"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> InputAction;
};


UCLASS()
class ASHSOUL_API UInputConfigData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> InputMappingContext;
		
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(TitleOverride="InputAction"))
	TArray<FAshInputActionConfig> NativeInputActions;
	
	
	TObjectPtr<UInputAction> FindNativeInputAction(const FGameplayTag& GameplayTag);
};
