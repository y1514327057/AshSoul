#pragma once

#include "CoreMinimal.h"

class DebugHelper
{
public:
	static void Print(
		const FString& Message,
		const FColor& Color = FColor::Green,
		float Duration = 3.0f,
		int32 Key = -1
	)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				Key,
				Duration,
				Color,
				Message
			);
		} 
		UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
	}

	static void Print(
		const TCHAR* Message,
		const FColor& Color = FColor::Green,
		float Duration = 3.0f,
		int32 Key = -1
	)
	{
		Print(FString(Message), Color, Duration, Key);
	}
};
