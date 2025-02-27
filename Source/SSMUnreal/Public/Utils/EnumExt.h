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
	/**
	 * @brief Determines if Flag is set in Enum.
	 * @param Enum The enum (byte) to check for Flag.
	 * @param Flag The flag value.
	 * @return True if the flag is set. False otherwise.
	 */
	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Has",
			ToolTip = "Determines if Flag is set in Enum",
			ShortTooltip= "Flag set in Enum?"))
	static bool HasFlag(const uint8 Enum, const uint8 Flag)
	{
		// UE_LOG(LogTemp, Display, TEXT("Has Flag: %u, %u"), Enum, Flag);
		return (Enum & Flag) == Flag;
	}

	/**
	 * @brief Checks if Enum is zero.
	 * @param Enum The enum (byte) to check if any flags are set.
	 * @return True if Enum is zero, false otherwise.
	 */
	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Has",
			ToolTip = "Determines if any flags are set in Enum",
			ShortTooltip= "Any set in Enum?"))
	static bool HasNoFlags(const uint8 Enum)
	{
		return Enum == 0;
	}

	/**
	 * @brief Sets the specified Flag in Enum.
	 * @param Enum The enum (byte) to set flags in.
	 * @param Flag the flag to set.
	 * @return The new enum (byte).
	 */
	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Set",
			ToolTip = "Set Flag in Enum"))
	static uint8 SetFlag(const uint8 Enum, const uint8 Flag)
	{
		return Enum | Flag;
	}

	/**
	 * @brief Clears (unsets) the specified Flag in Enum.
	 * @param Enum The enum (byte) to unset flags in.
	 * @param Flag The flag to unset.
	 * @return The new enum (byte).
	 */
	UFUNCTION(
		BlueprintPure,
		Category = "RC_Helpers",
		meta = (Keywords = "Enum Flag Byte Clear",
			ToolTip = "Clears Flag in Enum."))
	static uint8 ClearFlag(const uint8 Enum, const uint8 Flag)
	{
		return Enum & ~Flag;
	}
};
