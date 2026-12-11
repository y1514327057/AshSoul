// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "Ash_PlayerState.generated.h"

class UAsh_AttributeSet;
class UAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class ASHSOUL_API AAsh_PlayerState : public APlayerState,public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AAsh_PlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
private:
	UPROPERTY(VisibleAnywhere, Category="Ash|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	
	UPROPERTY(EditDefaultsOnly, Category="Ash|Abilities")
	TObjectPtr<UAsh_AttributeSet> AttributeSet;
};
