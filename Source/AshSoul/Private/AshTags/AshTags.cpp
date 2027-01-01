#include "AshTags/AshTags.h"

namespace AshTags
{
	namespace Status
	{
		UE_DEFINE_GAMEPLAY_TAG(JumpToFinisher, "Player.Status.JumpToFinisher");
	}

	namespace WeaponsEquipmentEvent
	{
		UE_DEFINE_GAMEPLAY_TAG(Sword, "Player.Weapon.Sword");
	}

	namespace Abilities
	{
		UE_DEFINE_GAMEPLAY_TAG(EquipSword, "Player.Ability.Equip.Sword");
		UE_DEFINE_GAMEPLAY_TAG(UnequipSword, "Player.Ability.Unequip.Sword");
		UE_DEFINE_GAMEPLAY_TAG(Light_Attack, "Player.Ability.Attack.Light.Sword");
		UE_DEFINE_GAMEPLAY_TAG(Heavy_Attack, "Player.Ability.Attack.Heavy.Sword");
	}

	namespace EnemyAbilities
	{
		UE_DEFINE_GAMEPLAY_TAG(Attack_Melee, "Enemy.Ability.Attack.Melee");
		UE_DEFINE_GAMEPLAY_TAG(Attack_Ranged, "Enemy.Ability.Attack.Ranged");
		UE_DEFINE_GAMEPLAY_TAG(EquipSword, "Enemy.Ability.Equip.Sword");
	}

	namespace SharedAbilities
	{
		UE_DEFINE_GAMEPLAY_TAG(HitReact, "Shared.Ability.HitReact");
	}

	namespace WeaponsEquipmentEvent
	{
		UE_DEFINE_GAMEPLAY_TAG(Equip, "WeaponsEquipment.Equip");
		UE_DEFINE_GAMEPLAY_TAG(Unequip, "WeaponsEquipment.Unequip");
	}

	namespace EnemyWeapon
	{
		UE_DEFINE_GAMEPLAY_TAG(Weapon, "EnemyWeapon.Weapon")
	}

	namespace SharedEvents
	{
		UE_DEFINE_GAMEPLAY_TAG(MeleeHit, "Shared.Event.MeleeHit");
		UE_DEFINE_GAMEPLAY_TAG(HitReactEvent, "Shared.Event.HitReact");
	}

	namespace SharedSetByCaller
	{
		UE_DEFINE_GAMEPLAY_TAG(BaseDamage, "Shared.SetByCaller.BaseDamage");

		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG(AttackTypeLight, "Shared.Player.SetByCaller.AttackType.Light");
			UE_DEFINE_GAMEPLAY_TAG(AttackTypeHeavy, "Shared.Player.SetByCaller.AttackType.Heavy");
		}
	}
}
