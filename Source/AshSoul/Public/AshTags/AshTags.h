#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace AshTags
{
	namespace Abilities
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Dodge);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Heal);
		
	}
	namespace States
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attacking);
	}

	namespace Events
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(LightAttack);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(ComboWindowOpen);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(ComboWindowClose);
	}
}
