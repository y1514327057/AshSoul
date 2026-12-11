#include "AshTags/AshTags.h"

namespace AshTags
{
	namespace Abilities
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack, "AshTags.Abilities.Attack", "Attack for Player")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Dodge, "AshTags.Abilities.Dodge", "Dodge for Player")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Heal, "AshTags.Abilities.Heal", "Heal for Player")
	}
	
	namespace States
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attacking, "AshTags.States.Attacking", "Character is attacking");
	}

	namespace Events
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(LightAttack, "AshTags.Events.LightAttack", "Light attack input event");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(ComboWindowOpen, "AshTags.Events.ComboWindowOpen", "Open combo window");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(ComboWindowClose, "AshTags.Events.ComboWindowClose", "Close combo window");
	}
}
