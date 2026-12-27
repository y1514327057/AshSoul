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
		
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Light_Attack);
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Heavy_Attack);
		
		
	}
	//通知装卸武器的通知 给ANS用
	namespace WeaponsEquipmentEvent
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Equip);
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Unequip);
	}
}
