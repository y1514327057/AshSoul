// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ash_BaseCharacter.h"
#include "Ash_EnemyCharacter.generated.h"

class UEnemyCombatComponent;

UCLASS()
class ASHSOUL_API AAsh_EnemyCharacter : public AAsh_BaseCharacter
{
	GENERATED_BODY()

public:
	AAsh_EnemyCharacter();


	virtual UAbilitySystemComponent*
	GetAbilitySystemComponent() const override;
	
	virtual void PossessedBy(AController* NewController) override;
	
	virtual UAsh_AttributeSet* GetAttributeSet() const override;
	
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	
protected:
	virtual void BeginPlay() override;

private:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat",meta=(AllowPrivateAccess="true"))
	TObjectPtr<UEnemyCombatComponent>EnemyCombatComponent;
	
	
	UPROPERTY(VisibleAnywhere, Category="Ash|Abilities")
	TObjectPtr<UAsh_AbilitySystemComponent> AbilitySystemComponent;
	//敌人属性集
	UPROPERTY(VisibleAnywhere, Category="Ash|Abilities")
	TObjectPtr<UAsh_AttributeSet> AttributeSet;
};
