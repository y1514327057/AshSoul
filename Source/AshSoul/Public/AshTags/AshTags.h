#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace AshTags
{
	namespace WeaponsEquipmentEvent
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Sword);
	}

	namespace Abilities
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(EquipSword);
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(UnequipSword);
	}
	namespace WeaponsEquipmentEvent
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Equip);
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Unequip);
	}
}
