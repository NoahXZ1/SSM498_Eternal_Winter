#pragma once

#include "CoreMinimal.h"
#include "Math/UnrealMathUtility.h"

namespace NumberExt
{
#pragma region Clamp
	/**
	 * @brief Clamp Value to be between 0 and 1.
	 * @tparam T Any real number.
	 * @param Value The value to clamp.
	 * @return The Value clamped between 0 and 1.
	 */
	template<typename T>
	constexpr T Clamp01(const T& Value)
	{
		return FMath::Clamp<T>(Value, 0, 1);
	}
#pragma endregion
};
