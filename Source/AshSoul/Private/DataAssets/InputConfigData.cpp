// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/InputConfigData.h"

TObjectPtr<UInputAction> UInputConfigData::FindNativeInputAction(const FGameplayTag& GameplayTag)
{
	for (auto & i:NativeInputActions)
	{
		if (i.InputTag == GameplayTag)
		{
			return i.InputAction;
		}
	}
	return nullptr;
}
