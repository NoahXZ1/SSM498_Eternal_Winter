#pragma once

#include "CoreMinimal.h"
#include "EnumExt.generated.h"

/**
 * @brief Some extension methods exposed to blueprints.
 */
UCLASS(meta=(BlueprintThreadSafe))
class UEnumExt : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "RC_Helpers")
	static bool HasFlag(const uint8& Enum, const uint8& Flag)
	{
		UE_LOG(LogTemp, Display, TEXT("Has Flag: %u, %u"), Enum, Flag);
		return (Enum & Flag) == Flag;
	}

	UFUNCTION(BlueprintPure, Category = "RC_Helpers")
	static uint8 SetFlag(const uint8& Enum, const uint8& Flag)
	{
		return Enum | Flag;
	}

	UFUNCTION(BlueprintPure, Category = "RC_Helpers")
	static uint8 ClearFlag(const uint8& Enum, const uint8& Flag)
	{
		return Enum & ~Flag;
	}
};
