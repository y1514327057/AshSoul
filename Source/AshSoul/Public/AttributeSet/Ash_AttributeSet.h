#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "Ash_AttributeSet.generated.h"

// 为每个属性生成：属性描述、读取、设置、初始化函数。
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class ASHSOUL_API UAsh_AttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UAsh_AttributeSet();
	
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	// 当前生命值。
	UPROPERTY(BlueprintReadOnly, Category="Ash|Attributes|Health")
	FGameplayAttributeData CurrentHealth;
	ATTRIBUTE_ACCESSORS(UAsh_AttributeSet, CurrentHealth)

	// 最大生命值。
	UPROPERTY(BlueprintReadOnly, Category="Ash|Attributes|Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UAsh_AttributeSet, MaxHealth)

	// 当前怒气。
	UPROPERTY(BlueprintReadOnly, Category="Ash|Attributes|Rage")
	FGameplayAttributeData CurrentRage;
	ATTRIBUTE_ACCESSORS(UAsh_AttributeSet, CurrentRage)

	// 最大怒气。
	UPROPERTY(BlueprintReadOnly, Category="Ash|Attributes|Rage")
	FGameplayAttributeData MaxRage;
	ATTRIBUTE_ACCESSORS(UAsh_AttributeSet, MaxRage)

	// 攻击力。
	UPROPERTY(BlueprintReadOnly, Category="Ash|Attributes|Damage")
	FGameplayAttributeData AttackPower;
	ATTRIBUTE_ACCESSORS(UAsh_AttributeSet, AttackPower)

	// 防御力。
	UPROPERTY(BlueprintReadOnly, Category="Ash|Attributes|Damage")
	FGameplayAttributeData DefensePower;
	ATTRIBUTE_ACCESSORS(UAsh_AttributeSet, DefensePower)


	// 本次计算产生的伤害，后续用于扣除生命值。
	UPROPERTY(BlueprintReadOnly, Category="Ash|Attributes|Damage")
	FGameplayAttributeData DamageTaken;
	ATTRIBUTE_ACCESSORS(UAsh_AttributeSet, DamageTaken)
};
