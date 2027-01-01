#pragma once

#include "CoreMinimal.h"
#include "AshEnumTyps.generated.h"
// 用于把蓝图查询结果展开成 Yes / No 两条执行线。
UENUM(BlueprintType)
enum class EAshTagCheckResult : uint8
{
	Yes,
	No
};

UENUM(BlueprintType)
enum class EAshCombatComponentValid : uint8
{
	Valid,
	Invalid,
};

UENUM(BlueprintType)
enum class EAshGEApplyValid : uint8
{
	Successful,
	Failed,
};
