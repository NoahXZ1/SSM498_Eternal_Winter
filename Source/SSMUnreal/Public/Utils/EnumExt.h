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
	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Has",
			ToolTip = "Determines if Flag is set in Enum",
			ShortTooltip= "Is Flag set in Enum?"))
	static bool HasFlag(const uint8 Enum, const uint8 Flag)
	{
		// UE_LOG(LogTemp, Display, TEXT("Has Flag: %u, %u"), Enum, Flag);
		return (Enum & Flag) == Flag;
	}

	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Has",
			ToolTip = "Determines if any flags are set in Enum",
			ShortTooltip= "Is any flag set in Enum?"))
	static bool HasNoFlags(const uint8 Enum)
	{
		return Enum == 0;
	}

	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Set",
			ToolTip = "Sets Flag in Enum"))
	static uint8 SetFlag(const uint8 Enum, const uint8 Flag)
	{
		return Enum | Flag;
	}

	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Clear",
			ToolTip = "Clears Flag in Enum."))
	static uint8 ClearFlag(const uint8 Enum, const uint8 Flag)
	{
		return Enum & ~Flag;
	}

	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Clear All",
			ToolTip = "Clears all flags in Enum"))
	static uint8 ClearAllFlags(const uint8 Flag)
	{
		return Flag & 0;
	}
};
