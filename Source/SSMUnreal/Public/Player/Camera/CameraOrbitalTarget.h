// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraTarget.h"
#include "GameFramework/Actor.h"
#include "CameraOrbitalTarget.generated.h"

/**
 * @brief A camera target that orbits around some point.
 */
UCLASS(Abstract)
class SSMUNREAL_API ACameraOrbitalTarget : public ACameraTarget
{
	GENERATED_BODY()

#pragma region Variables
#pragma region Settings

protected:
	/**
	 * @brief The distance from the target to the orbital point.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category = "Camera",
		meta=(Units="m"))
	double OrbitRadius = 2500.0;

	/**
	 * @brief The center of the orbit.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category = "Camera",
		meta=(Units="m"))
	FVector OrbitCenter = FVector::Zero();

protected:
#pragma endregion
#pragma endregion

#pragma region Methods
#pragma region Getters / Setters

public:
	/**
	 * @brief Gets the distance from the target to the orbital point.
	 * @return The distance from the target to the orbital point.
	 */
	[[nodiscard]] double GetRadius() const
	{
		return OrbitRadius;
	}

	/**
	 * @brief Sets the distance from the target to the orbital point.
	 * @param Distance The new distance from the target to the orbital point.
	 */
	void SetRadius(const double Distance)
	{
		this->OrbitRadius = Distance;
	}

	/**
	 * @brief Gets the center of the orbit.
	 * @return The center of the orbit.
	 */
	[[nodiscard]] FVector GetCenter() const
	{
		return OrbitCenter;
	}

	/**
	 * @brief Sets the center of the orbit.
	 * @param Center The new center of the orbit.
	 */
	void SetCenter(const FVector& Center)
	{
		this->OrbitCenter = Center;
	}

	/**
	 * @brief Sets the rotation of the orbital (centered around itself). This is
	 * analogous to setting the ϑ value for polar coordinated.
	 * @param Rotation The new rotation of the orbital.
	 * @return The copy of the new actual position of the target.
	 */
	FVector SetTheta(const FRotator& Rotation);

	/**
	 * @brief Sets the rotation of the orbital (centered around itself). This is
	 * analogous to setting the ϑ value for polar coordinated.
	 * @param Rotation The new rotation of the orbital.
	 * @return The copy of the new actual position of the target.
	 */
	FVector SetTheta(const FQuat& Rotation);

	/**
	 * @brief Sets the rotation of the orbital (centered around itself). This is
	 * analogous to setting the ϑ value for polar coordinated.
	 * @param Forwards The new forwards vector of the orbital.
	 * @return The copy of the new actual position of the target.
	 */
	FVector SetTheta(const FVector& Forwards);

	/**
	 * @brief Sets orbital parameters.
	 * @param Center The center of orbit.
	 * @param Target Where we want to place the target. The actual position of
	 * the target will be calculated to be within Distance of the Center. 
	 * @return The copy of the new actual position of the target.
	 */
	FVector SetOrbit(const FVector& Center, const FVector& Target);

	/**
	 * @brief Sets orbital parameters.
	 * @param Target Where we want to place the target. The actual position of
	 * the target will be calculated to be within Distance of the Center. 
	 * @return The copy of the new actual position of the target.
	 */
	FVector SetOrbit(const FVector& Target);
#pragma endregion
#pragma endregion
};
