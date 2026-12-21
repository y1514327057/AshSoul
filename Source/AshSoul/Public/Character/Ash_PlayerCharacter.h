// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ash_BaseCharacter.h"
#include "Ash_PlayerCharacter.generated.h"

class UPlayerCombatComponent;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class ASHSOUL_API AAsh_PlayerCharacter : public AAsh_BaseCharacter
{
	GENERATED_BODY()

public:
	AAsh_PlayerCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual UAsh_AttributeSet* GetAttributeSet() const override;
	//控制器控制角色时 PossessedBy()：主要用于服务器端，当 Controller 接管 Character 时执行。
	virtual void PossessedBy(AController* NewController) override;
	//客户端网络复制时
	//玩家状态同步 用于客户端，当 Character 的 PlayerState 属性通过网络复制发生更新时执行。
	virtual void OnRep_PlayerState() override;
	
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	
protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera",
		meta=(AllowPrivateAccess="true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera",
		meta=(AllowPrivateAccess="true"))
	TObjectPtr<UCameraComponent> FollowCamera;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat",meta=(AllowPrivateAccess="true"))
	TObjectPtr<UPlayerCombatComponent>PlayerCombatComponent;
};
