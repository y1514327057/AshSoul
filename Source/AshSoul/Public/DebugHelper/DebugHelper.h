#pragma once

#include "CoreMinimal.h"
#include "Engine/Engine.h"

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
	
	// 打印“标题: 浮点数”，例如 FinalDamage: 50.0。
	static void Print(
		const FString& FloatTitle,
		float FloatValueToPrint,
		int32 InKey = -1,
		const FColor& Color = FColor::Green,
		float Duration = 7.f)
	{
		const FString FinalMessage =
			FloatTitle
			+ TEXT(": ")
			+ FString::SanitizeFloat(FloatValueToPrint);

		// 复用已有的字符串版 Print，同时输出到屏幕和日志。
		Print(FinalMessage, Color, Duration, InKey);
	}
};
