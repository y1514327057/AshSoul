// Fill out your copyright notice in the Description page of Project Settings.


#include "AttributeSet/Ash_AttributeSet.h"

#include "GameplayEffectExtension.h"
#include "DebugHelper/DebugHelper.h"

UAsh_AttributeSet::UAsh_AttributeSet()
{
	InitCurrentHealth(1.F);
	InitMaxHealth(1.f);
	InitCurrentRage(1.F);
	InitMaxRage(1.F);
	InitAttackPower(1.F);
	InitDefensePower(1.F);
	InitDamageTaken(0.f);
}

void UAsh_AttributeSet::PostGameplayEffectExecute(
	const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// 限制当前生命值。
	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
	{
		const float NewCurrentHealth = FMath::Clamp(
			GetCurrentHealth(),
			0.f,
			GetMaxHealth());

		SetCurrentHealth(NewCurrentHealth);

		// 调试：限制后的生命值。
		DebugHelper::Print(TEXT("[Attribute] CurrentHealth"), NewCurrentHealth, 4201, FColor::Green);
	}

	// 限制当前怒气值。
	if (Data.EvaluatedData.Attribute == GetCurrentRageAttribute())
	{
		const float NewCurrentRage = FMath::Clamp(
			GetCurrentRage(),
			0.f,
			GetMaxRage());

		SetCurrentRage(NewCurrentRage);

		// 调试：限制后的怒气值。
		DebugHelper::Print(TEXT("[Attribute] CurrentRage"), NewCurrentRage, 4202, FColor::Yellow);
	}

	// 消费本次伤害，并扣除生命值。
	if (Data.EvaluatedData.Attribute == GetDamageTakenAttribute())
	{
		const float OldHealth = GetCurrentHealth();
		const float DamageDone = GetDamageTaken();

		// 调试：扣血前的生命值、本次伤害。
		DebugHelper::Print(TEXT("[Damage] OldHealth"), OldHealth, 4203, FColor::Cyan);
		DebugHelper::Print(TEXT("[Damage] DamageTaken"), DamageDone, 4204, FColor::Red);

		// 中间伤害数据读取后清零。
		SetDamageTaken(0.f);

		const float NewCurrentHealth = FMath::Clamp(
			OldHealth - DamageDone,
			0.f,
			GetMaxHealth());

		SetCurrentHealth(NewCurrentHealth);

		// 调试：扣血后的生命值。
		DebugHelper::Print(TEXT("[Attribute] CurrentHealth"), NewCurrentHealth, 4201, FColor::Green);
	}
}