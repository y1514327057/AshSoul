#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace AshTags
{
	// 连击中允许跳转到终结技的状态标签。
	namespace Status
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(JumpToFinisher);
	}
	
	
	//武器装备事件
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
	
	namespace EnemyAbilities
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack_Melee);
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack_Ranged);
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(EquipSword);
		
	}
	// 玩家、敌人共享的能力。
	namespace SharedAbilities
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
	}

	
	//通知装卸武器的通知 给ANS用
	namespace WeaponsEquipmentEvent
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Equip);
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Unequip);
	}

	namespace EnemyWeapon
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Weapon);
	}


	//共享事件
	namespace SharedEvents
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(MeleeHit);

		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReactEvent);
	}

	//共享逻辑
	namespace SharedSetByCaller
	{
		ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(BaseDamage);
		
		namespace Player
		{
			ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(AttackTypeLight);
			ASHSOUL_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(AttackTypeHeavy);
		}
	}
}
