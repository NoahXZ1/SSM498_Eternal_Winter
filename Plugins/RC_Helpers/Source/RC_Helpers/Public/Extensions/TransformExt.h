#pragma once

using namespace UE::Math;

/**
 * @brief Contains methods that extend the functionality of vectors.
 * @author Ryan Chang
 */
namespace TransformExt
{
#pragma region Vectors
	/**
	 * @brief A 4 dimensional axis enum.
	 */
	namespace EAxis4D
	{
		enum Type
		{
			X, Y, Z, W
		};
	}

#pragma region Conversions
	/**
	 * @brief Converts a 2D vector into a 3D vector.
	 * @param V Input vector.
	 * @param Axis Which axis should be used for the conversion? This axis will be replaced with the value of @p Repl.
	 * @param Repl The value substituted into the provided axis.
	 * @return The converted vector.
	 */
	template <typename T>
	TVector<T> ToVector3(
		const TVector2<T>& V,
		const EAxis4D::Type Axis = EAxis4D::Z,
		const T Repl = 0)
	{
		switch (Axis)
		{
		case EAxis4D::X:
			return UE::Math::TVector<T>(Repl, V.X, V.Y);
		case EAxis4D::Y:
			return UE::Math::TVector<T>(V.X, Repl, V.Y);
		default:
			return UE::Math::TVector<T>(V.X, V.Y, Repl);
		}
	}

	/**
	 * @brief Converts a 3D vector into a 2D vector.
	 * @param V Input vector.
	 * @param Axis Which axis should be used for the conversion? This axis will be ignored in the new vector.
	 * @return The converted vector.
	 */
	template <typename T>
	TVector2<T> ToVector2(
		const TVector<T>& V,
		const EAxis4D::Type Axis = EAxis4D::Z)
	{
		switch (Axis)
		{
		case EAxis4D::X:
			return UE::Math::TVector2<T>(V.Y, V.Z);
		case EAxis4D::Y:
			return UE::Math::TVector2<T>(V.X, V.Z);
		default:
			return UE::Math::TVector2<T>(V.X, V.Y);
		}
	}

	/**
	 * Converts a cartesian coordinate to a polar coordinate. x = r and y = theta.
	 * @param V The vector to convert. 
	 * @return The converted vector.
	 */
	template <typename T>
	TVector2<T> ToPolar(const TVector2<T>& V)
	{
		return UE::Math::TVector2<T>(
			// Value for r
			sqrt(V.X * V.X + V.Y * V.Y),
			// Value for theta
			atan2(V.Y, V.X)
		);
	}

	template <typename T>
	TVector2<T> ToCartesian(const TVector2<T>& V)
	{
		return UE::Math::TVector2<T>(
			V.Y * cos(V.X),
			V.Y * sin(V.X)
		);
	}
#pragma endregion
#pragma endregion

#pragma region Rotator
	/**
	 * @brief Creates a copy of the rotator without the roll component.
	 * @param Rotator The rotator to convert. 
	 * @return A rotator with the Roll set to 0.
	 */
	template <typename T>
	TRotator<T> WithoutRoll(const TRotator<T>& Rotator)
	{
		return TRotator<T>(Rotator.Pitch, Rotator.Yaw, 0);
	}

	/**
	 * @brief Creates a copy of the rotator without the Yaw component.
	 * @param Rotator The rotator to convert. 
	 * @return A rotator with the Yaw set to 0.
	 */
	template <typename T>
	TRotator<T> WithoutYaw(const TRotator<T>& Rotator)
	{
		return TRotator<T>(Rotator.Pitch, 0, Rotator.Roll);
	}

	/**
	 * @brief Creates a copy of the rotator without the Pitch component.
	 * @param Rotator The rotator to convert. 
	 * @return A rotator with the Pitch set to 0.
	 */
	template <typename T>
	TRotator<T> WithoutPitch(const TRotator<T>& Rotator)
	{
		return TRotator<T>(0, Rotator.Yaw, Rotator.Roll);
	}
#pragma endregion

#pragma region ToString
	/**
	 * Formats the vector into the format (x, y, z).
	 * @param V The vector to format as a string. 
	 * @return The formatted string.
	 */
	template <typename T>
	FString CoordStr(const TVector<T>& V)
	{
		return FString::Printf(TEXT("(%.4f, %.4f, %.4f)"), V.X, V.Y, V.Z);
	}

	/**
	 * Formats the vector into the format (x, y).
	 * @param V The vector to format as a string. 
	 * @return The formatted string.
	 */
	template <typename T>
	FString CoordStr(const TVector2<T>& V)
	{
		return FString::Printf(TEXT("(%.4f, %.4f)"), V.X, V.Y);
	}

	/**
	 * Formats the vector into the format (x, y, z, w).
	 * @param V The vector to format as a string. 
	 * @return The formatted string.
	 */
	template <typename T>
	FString CoordStr(const TVector4<T>& V)
	{
		return FString::Printf(
			TEXT("(%.4f, %.4f, %.4f, %.4f)"),
			V.X,
			V.Y,
			V.Z,
			V.W);
	}
#pragma endregion
}
