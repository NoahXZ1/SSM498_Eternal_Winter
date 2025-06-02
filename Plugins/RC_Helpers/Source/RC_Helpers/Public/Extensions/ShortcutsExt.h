#pragma once

#pragma region Macros
#pragma region Text
/**
 * @brief Resolves a Boolean value to either the TEXT "True" or "False".
 * @param Boolean The boolean or boolean-like structure.
 */
#define TF_TEXT(Boolean) Boolean ? TEXT("True") : TEXT("False")

/**
 * @brief Resolves a Boolean value to either the TEXT "Yes" or "No".
 * @param Boolean The boolean or boolean-like structure.
 */
#define YN_TEXT(Boolean) Boolean ? TEXT("Yes") : TEXT("No")

/**
 * @brief Resolves a Boolean value to either the TEXT "Success" or "Failure".
 * @param Boolean The boolean or boolean-like structure.
 */
#define SF_TEXT(Boolean) Boolean ? TEXT("Sucess") : TEXT("Failure")

/**
 * @brief Resolves a Boolean value to either TrueStr or FalseStr.
 * @param Boolean The boolean or boolean-like structure.
 * @param TrueStr The string to use if Boolean is true.
 * @param FalseStr The string to use if Boolean is false.
 */
#define TF_CUST(Boolean, TrueStr, FalseStr) \
	Boolean ? TEXT(TrueStr) : TEXT(FalseStr)
#pragma endregion
#pragma endregion

/**
 * @brief Includes very short functions that serve to reduce numbers of lines
 * written in the main code.
 */
namespace ShortcutsExt
{
#pragma region Transformations
	/**
	 * Transform position.
	 * @param From Transform from.
	 * @param To Transform to.
	 * @return The relative position.
	 */
	inline FVector TransformPosition(const AActor* From, const AActor* To)
	{
		return From->GetActorTransform().TransformPosition(
			To->GetActorLocation());
	}

	/**
	 * Transform rotation.
	 * @param From Transform from.
	 * @param To Transform to.
	 * @return The relative rotation.
	 */
	inline FQuat TransformRotation(const AActor* From, const AActor* To)
	{
		return From->GetActorTransform().TransformRotation(To->GetActorQuat());
	}

	/**
	 * Transform position, scale ignored.
	 * @param From Transform from.
	 * @param To Transform to.
	 * @return The relative position, scale ignored.
	 */
	inline FVector TransformPositionNoScale(
		const AActor* From,
		const AActor* To)
	{
		return From->GetActorTransform().TransformPositionNoScale(
			To->GetActorLocation());
	}
#pragma endregion

#pragma region Debug
#pragma region Drawing
	/**
	 * @brief Draws the location of Actor.
	 * @param Actor The actor.
	 * @param Color Color of the location.
	 * @param DeltaTime The delta time.
	 * @param Size Size of the point drawn.
	 * @param DepthPriority Forces this to be drawn in front of other things if
	 * set above 0.
	 */
	inline void DrawDebugLocation(
		const AActor* Actor,
		const FColor& Color,
		const float DeltaTime,
		const float Size = 10,
		const uint8 DepthPriority = 0)
	{
		DrawDebugPoint(
			Actor->GetWorld(),
			Actor->GetActorLocation(),
			Size,
			Color,
			false,
			DeltaTime,
			DepthPriority);
	}

	/**
	 * @brief Draws the location of Actor, persistently.
	 * @param Actor The actor.
	 * @param Color Color of the location.
	 * @param Size Size of the point drawn.
	* @param DepthPriority Forces this to be drawn in front of other things if
	 * set above 0. 
	 */
	inline void DrawDebugLocationPersistent(
		const AActor* Actor,
		const FColor& Color,
		const float Size = 10,
		const uint8 DepthPriority = 0)
	{
		DrawDebugPoint(
			Actor->GetWorld(),
			Actor->GetActorLocation(),
			Size,
			Color,
			true,
			-1,
			DepthPriority);
	}

	/**
	 * @brief Draws a ray.
	 * @param World The world.
	 * @param Origin Where to start drawing.
	 * @param Direction Direction of the way.
	 * @param ArrowSize Size of the arrow.
	 * @param Color Color of the debug drawing.
	 * @param LifeTime How long to display the ray for. Recommended that this be
	 * set to DeltaTime is available.
	 * @param DepthPriority Forces this to be drawn in front of other things if
	 * set above 0. 
	 * @param Thickness Thickness of the ray. 
	 */
	inline void DrawDebugRay(
		const UWorld* World,
		const FVector& Origin,
		const FVector& Direction,
		const float ArrowSize,
		FColor const& Color,
		const float LifeTime = -1.f,
		const uint8 DepthPriority = 0,
		const float Thickness = 0.f)
	{
		DrawDebugDirectionalArrow(
			World,
			Origin,
			Origin + Direction,
			ArrowSize,
			Color,
			false,
			LifeTime,
			DepthPriority,
			Thickness);
	}

	/**
	 * @brief Draws a persistant ray.
	 * @param World The world.
	 * @param Origin Where to start drawing.
	 * @param Direction Direction of the way.
	 * @param ArrowSize Size of the arrow.
	 * @param Color Color of the debug drawing.
	 * @param DepthPriority Forces this to be drawn in front of other things if
	 * set above 0. 
	 * @param Thickness Thickness of the ray. 
	 */
	inline void DrawDebugRayPersistent(
		const UWorld* World,
		const FVector& Origin,
		const FVector& Direction,
		const float ArrowSize,
		FColor const& Color,
		const uint8 DepthPriority = 0,
		const float Thickness = 0.f)
	{
		DrawDebugDirectionalArrow(
			World,
			Origin,
			Origin + Direction,
			ArrowSize,
			Color,
			true,
			-1,
			DepthPriority,
			Thickness);
	}
#pragma endregion
#pragma endregion
}
