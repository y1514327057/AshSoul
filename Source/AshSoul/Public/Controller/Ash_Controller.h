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
	/**
* UE 引用类型选择
你引用的是类，还是对象/资源？

类（UClass）

立即使用：TSubclassOf

按需加载：TSoftClassPtr


对象 / 资源	

保持硬引用：TObjectPtr

按需加载：TSoftObjectPtr

仅观察存活对象：TWeakObjectPtr
	 */
public:
	AAsh_Controller();
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	//Controller拥有这个配置InputConfigData的引用
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="InputComponentData", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UInputConfigData> InputConfigData;

	//基础移动
#pragma region
	void Input_Jump();
	void Input_Move(const FInputActionValue& InputValue);
	void Input_Look(const FInputActionValue& InputValue);
#pragma endregion
	//能力输入
#pragma region
	void AbilityInputPressed(FGameplayTag InputTag);
	void AbilityInputReleased(FGameplayTag InputTag);
#pragma endregion
};
