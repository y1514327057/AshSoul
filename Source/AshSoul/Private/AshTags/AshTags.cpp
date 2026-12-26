#include "AshTags/AshTags.h"

namespace AshTags
{
	namespace WeaponsEquipmentEvent
	{
		UE_DEFINE_GAMEPLAY_TAG(Sword, "Player.Weapon.Sword");
	}

	namespace Abilities
	{
		UE_DEFINE_GAMEPLAY_TAG(EquipSword, "Player.Ability.Equip.Sword");
		UE_DEFINE_GAMEPLAY_TAG(UnequipSword, "Player.Ability.Unequip.Sword");
		UE_DEFINE_GAMEPLAY_TAG(Light_Attack, "Player.Ability.Attack.Light.Sword");
	}

	namespace WeaponsEquipmentEvent
	{
		UE_DEFINE_GAMEPLAY_TAG(Equip, "WeaponsEquipment.Equip");
		UE_DEFINE_GAMEPLAY_TAG(Unequip, "WeaponsEquipment.Unequip");
	}
}
