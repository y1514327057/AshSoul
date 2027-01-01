// Fill out your copyright notice in the Description page of Project Settings.


#include "GEExecutionCalculation/AshEffectExecutionCalculation.h"

#include "AshTags/AshTags.h"
#include "AttributeSet/Ash_AttributeSet.h"
#include "DebugHelper/DebugHelper.h"

struct FAshDamageCapture
{
	//宏展开定义  FProperty* AttackPowerProperty;
	// FGameplayEffectAttributeCaptureDefinition AttackPowerDef;
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower)
	DECLARE_ATTRIBUTE_CAPTUREDEF(DefensePower)

	FAshDamageCapture()
	{
		//构造函数寻找
		//true 和 false 的区别
		// 假设攻击者发动技能时攻击力为 100，命中前获得增益，攻击力变成 150。  true可能有快照在创建Spec时，可能会100
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAsh_AttributeSet, AttackPower, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAsh_AttributeSet, DefensePower, Target, false);
	}
};

static const FAshDamageCapture& GetAshDamageCapture()
{
	static FAshDamageCapture AshDamageCapture;
	return AshDamageCapture;
}

UAshEffectExecutionCalculation::UAshEffectExecutionCalculation()
{
	// 找到属性集中 AttackPower 的字段定义。
	// FProperty* AttackPowerProperty = FindFieldChecked<FProperty>(
	// 	UAsh_AttributeSet::StaticClass(),
	// 	GET_MEMBER_NAME_CHECKED(UAsh_AttributeSet, AttackPower)
	// );
	//
	// // 捕获来源方（攻击者）的攻击力，不使用数值快照。
	// FGameplayEffectAttributeCaptureDefinition AttackPowerCaptureDefinition(
	// 	AttackPowerProperty,
	// 	EGameplayEffectAttributeCaptureSource::Source,
	// 	false
	// );

	// 注册本计算类需要捕获的属性。
	// RelevantAttributesToCapture.Add(AttackPowerCaptureDefinition);

	RelevantAttributesToCapture.Add(GetAshDamageCapture().AttackPowerDef);
	RelevantAttributesToCapture.Add(GetAshDamageCapture().DefensePowerDef);
}

void UAshEffectExecutionCalculation::Execute_Implementation(
	const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	

	// 获取当前正在执行的效果 Spec。
	const FGameplayEffectSpec& EffectSpec = ExecutionParams.GetOwningSpec();

	// 准备属性评估使用的来源、目标标签。
	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags =
		EffectSpec.CapturedSourceTags.GetAggregatedTags();
	EvaluateParameters.TargetTags =
		EffectSpec.CapturedTargetTags.GetAggregatedTags();


	// 获取攻击者的攻击力。
	float SourceAttackPower = 0.f;
	const bool bAttackPowerCaptured = ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		GetAshDamageCapture().AttackPowerDef,
		EvaluateParameters,
		SourceAttackPower);


	// 获取通过 SetByCaller 写入的基础伤害、轻击连招次数。
	float BaseDamage = 0.f;
	int32 UsedLightAttackComboCount = 0;
	int32 UsedHeavyAttackComboCount = 0;

	for (const TPair<FGameplayTag, float>& TagMagnitude
	     : EffectSpec.SetByCallerTagMagnitudes)
	{
		if (TagMagnitude.Key.MatchesTagExact(
			AshTags::SharedSetByCaller::BaseDamage))
		{
			BaseDamage = TagMagnitude.Value;
		}

		if (TagMagnitude.Key.MatchesTagExact(
			AshTags::SharedSetByCaller::Player::AttackTypeLight))
		{
			UsedLightAttackComboCount =
				static_cast<int32>(TagMagnitude.Value);
		}

		if (TagMagnitude.Key.MatchesTagExact(
			AshTags::SharedSetByCaller::Player::AttackTypeHeavy))
		{
			UsedHeavyAttackComboCount =
				static_cast<int32>(TagMagnitude.Value);
		}
	}


	// 获取被攻击者的防御力。
	float TargetDefensePower = 0.f;
	const bool bDefensePowerCaptured = ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		GetAshDamageCapture().DefensePowerDef,
		EvaluateParameters,
		TargetDefensePower);

	// 固定 Key 刷新屏幕中的本次计算值；Output Log 仍会记录每次命中。
	// DebugHelper::Print(TEXT("[Damage] SourceAttackPower"), SourceAttackPower, 4101, FColor::Cyan);
	// DebugHelper::Print(TEXT("[Damage] BaseDamage before combo"), BaseDamage, 4102, FColor::Cyan);
	// DebugHelper::Print(TEXT("[Damage] LightComboCount"), static_cast<float>(UsedLightAttackComboCount), 4103, FColor::Cyan);
	// DebugHelper::Print(TEXT("[Damage] HeavyComboCount"), static_cast<float>(UsedHeavyAttackComboCount), 4104, FColor::Cyan);
	// DebugHelper::Print(TEXT("[Damage] TargetDefensePower"), TargetDefensePower, 4105, FColor::Cyan);

	if (!bAttackPowerCaptured)
	{
		// DebugHelper::Print(TEXT("[Damage] Failed to capture source AttackPower."), FColor::Red, 7.f, 4108);
	}
	if (!bDefensePowerCaptured)
	{
		// DebugHelper::Print(TEXT("[Damage] Failed to capture target DefensePower."), FColor::Red, 7.f, 4109);
	}
	
	
	//计算Calculate
	// 轻击：第一段不加成，之后每增加一段增加 5%。
	if (UsedLightAttackComboCount != 0)
	{
		const float DamageIncreasePercentLight =
			(UsedLightAttackComboCount - 1) * 0.05f + 1.f;

		BaseDamage *= DamageIncreasePercentLight;
	}
	
	
	// 重击：第一段增加 15%，第二段增加 30%，依此类推。
	if (UsedHeavyAttackComboCount != 0)
	{
		const float DamageIncreasePercentHeavy =
			UsedHeavyAttackComboCount * 0.15f + 1.f;

		BaseDamage *= DamageIncreasePercentHeavy;
	}

	// DebugHelper::Print(TEXT("[Damage] BaseDamage after combo"), BaseDamage, 4106, FColor::Yellow);

	
	// 当前公式要求防御力大于 0，避免除零。
	if (TargetDefensePower <= 0.f)
	{
		// DebugHelper::Print(
		// 	TEXT("[Damage] FinalDamageDone: skipped because TargetDefensePower <= 0."),
		// 	FColor::Red, 7.f, 4107);
		return;
	}
	
	// 最终伤害 = 修正后的基础伤害 × 攻击力 ÷ 防御力。
	const float FinalDamageDone =
		BaseDamage * SourceAttackPower / TargetDefensePower;

	// DebugHelper::Print(TEXT("[Damage] FinalDamageDone"), FinalDamageDone, 4107, FColor::Green);

	// 将本次伤害写入目标的 DamageTaken 属性。
	if (FinalDamageDone > 0.f)
	{
		OutExecutionOutput.AddOutputModifier(
			FGameplayModifierEvaluatedData(
				UAsh_AttributeSet::GetDamageTakenAttribute(),
				EGameplayModOp::Override,
				FinalDamageDone
			)
		);
	}
}
