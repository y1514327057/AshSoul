#include "NativeGameplayTags.h"


//DLL 导出 / 导入宏（Export / Import Macro）
//其他 UE 模块也能够访问你定义的 GameplayTag 变量。
namespace AshSoulInputTags
{
	ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Move);
	ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Look);
	ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Jump);
	ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_LightAttack);
	ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_HeavyAttack);
	ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Dodge);
}
