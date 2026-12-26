// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Ash_AbilitySystemComponent.generated.h"


struct FAshPlayerAbilitySet;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ASHSOUL_API UAsh_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);


	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly,
		Category = "Ash|Ability", meta=(ApplyLevel="1"))
	void GrantPlayerWeaponAbilities(
		const TArray<FAshPlayerAbilitySet>& InWeaponAbilities,
		int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilityHandles);

	//UPARAM(ref) 是 UE 的反射标记，可以让引用参数在蓝图中显示为输入引脚。
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Ash|Ability")
	void RemoveGrantedAbilities(UPARAM(ref) TArray<FGameplayAbilitySpecHandle>& InGrantedAbilityHandles);
};
