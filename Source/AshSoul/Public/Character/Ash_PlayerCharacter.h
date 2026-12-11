// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ash_BaseCharacter.h"
#include "Ash_PlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class ASHSOUL_API AAsh_PlayerCharacter : public AAsh_BaseCharacter
{
	GENERATED_BODY()

public:
	AAsh_PlayerCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//控制器控制角色时
	virtual void PossessedBy(AController* NewController) override;
	//客户端网络复制时
	//玩家状态同步
	virtual void OnRep_PlayerState() override;
protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera",
		meta=(AllowPrivateAccess="true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera",
		meta=(AllowPrivateAccess="true"))
	TObjectPtr<UCameraComponent> FollowCamera;
};
