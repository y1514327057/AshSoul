#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace AshTags
{
	namespace Weapons
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Sword);
	}

	namespace Abilities
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(EquipSword);
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(UnequipSword);
	}
}
