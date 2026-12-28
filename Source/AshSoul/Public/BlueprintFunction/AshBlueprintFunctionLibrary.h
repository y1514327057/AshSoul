// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AshBlueprintFunctionLibrary.generated.h"

class UAsh_AbilitySystemComponent;

// 用于把蓝图查询结果展开成 Yes / No 两条执行线。
UENUM(BlueprintType)
enum class EAshTagCheckResult : uint8
{
	Yes,
	No
};

/**
 * ASC 与 GameplayTag 的公共工具。
 * 支持角色、PlayerState、Controller，以及实现了能力系统接口的其他 Actor。
 */
UCLASS()
class ASHSOUL_API UAshBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	//根据Actor获取ASC
	static UAsh_AbilitySystemComponent* NativeGetAshASCFromActor(AActor* InActor);

	//蓝图函数
	UFUNCTION(BlueprintPure, Category="Ash|FunctionLibrary",
		meta=(DisplayName="Get Ash ASC From Actor", DefaultToSelf="InActor"))
	static UAsh_AbilitySystemComponent* GetAshASCFromActor(AActor* InActor);

	//添加标签
	UFUNCTION(BlueprintCallable, Category="Ash|FunctionLibrary", meta=(DefaultToSelf="InActor"))
	static void AddGameplayTagToActorIfNone(AActor* InActor, FGameplayTag TagToAdd);

	//移除标签
	UFUNCTION(BlueprintCallable, Category="Ash|FunctionLibrary", meta=(DefaultToSelf="InActor"))
	static void RemoveGameplayTagFromActorIfFound(AActor* InActor, FGameplayTag TagToRemove);

	//查询是否有tag
	static bool NativeDoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck, bool bExactMatch = false);

	// 蓝图查询入口：把查询结果展开为 Yes / No 执行引脚。
	UFUNCTION(BlueprintCallable, Category="Ash|FunctionLibrary",
		meta=(DisplayName="Does Actor Have Tag", DefaultToSelf="InActor",
			ExpandEnumAsExecs="OutResult", AdvancedDisplay="bExactMatch"))
	static void BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck,
	                                EAshTagCheckResult& OutResult, bool bExactMatch = false);
};
