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
		VisibleAnywhere,
		BlueprintGetter=GetOrbitRadius,
		BlueprintSetter=SetOrbitRadius)
	double OrbitRadius = 2500.0;

	/**
	 * @brief The center of the orbit.
	 */
	UPROPERTY(
		VisibleAnywhere,
		BlueprintGetter=GetOrbitCenter,
		BlueprintSetter=SetOrbitCenter)
	FVector OrbitCenter = FVector::Zero();

	/**
	 * @brief The rotation of the orbit. This defines the angle of the orbit as
	 * well as the inclination.
	*/
	UPROPERTY(
		VisibleAnywhere,
		BlueprintGetter=GetOrbitRotation,
		BlueprintSetter=SetOrbitRotation)
	FRotator OrbitRotation = FRotator::ZeroRotator;
#pragma endregion
#pragma endregion

#pragma region Methods
public:
	virtual void Tick(float DeltaSeconds) override;
	
#pragma region Getters / Setters

public:
	/**
	 * @brief Gets the distance from the target to the orbital point.
	 * @return The distance from the target to the orbital point.
	 */
	UFUNCTION(BlueprintCallable)
	[[nodiscard]] double GetOrbitRadius() const
	{
		return OrbitRadius;
	}

	/**
	 * @brief Sets the distance from the target to the orbital point.
	 * @param Radius The new distance from the target to the orbital point.
	 */
	UFUNCTION(BlueprintCallable)
	void SetOrbitRadius(const double Radius)
	{
		SetOrbitParameters(OrbitCenter, Radius, OrbitRotation);
	}

	/**
	 * @brief Gets the center of the orbit.
	 * @return The center of the orbit.
	 */
	UFUNCTION(BlueprintCallable)
	[[nodiscard]] FVector GetOrbitCenter() const
	{
		return OrbitCenter;
	}

	/**
	 * @brief Sets the center of the orbit.
	 * @param Center The new center of the orbit.
	 */
	UFUNCTION(BlueprintCallable)
	void SetOrbitCenter(const FVector& Center)
	{
		SetOrbitParameters(Center, OrbitRadius, OrbitRotation);
	}

	/**
	 * @brief Gets the rotation of the orbit.
	 * @return The rotation of the orbit.
	 */
	UFUNCTION(BlueprintCallable)
	[[nodiscard]] FRotator GetOrbitRotation() const
	{
		return OrbitRotation;
	}

	/**
	 * @brief Sets the rotation of the orbital (centered around itself). This is
	 * analogous to setting the ϑ value for polar coordinates.
	 * @param Rotation The new rotation of the orbital.
	 * @return The copy of the new actual position of the target.
	 */
	UFUNCTION(BlueprintCallable)
	void SetOrbitRotation(const FRotator& Rotation)
	{
		SetOrbitParameters(OrbitCenter, OrbitRadius, Rotation);
	}

	/**
	 * @brief Sets the rotation of the orbital (centered around itself). This is
	 * analogous to setting the ϑ value for polar coordinates.
	 * @param Rotation The new rotation of the orbital.
	 * @return The copy of the new actual position of the target.
	 */
	void SetOrbitRotation(const FQuat& Rotation)
	{
		SetOrbitParameters(OrbitCenter, OrbitRadius, Rotation.Rotator());
	}

	/**
	 * @brief Sets multiple parameters of the orbit.
	 * @param Center The new center of the orbit.
	 * @param Radius The new radius of the orbit.
	 * @param Rotation The new rotation of the orbit.
	 */
	FVector SetOrbitParameters(
		const FVector& Center,
		const double& Radius,
		const FRotator& Rotation);
	/**
	 * @brief Sets multiple parameters of the orbit.
	 * @param Center The new center of the orbit.
	 * @param Radius The new radius of the orbit.
	 */
	void SetOrbitParameters(
		const FVector& Center,
		const double& Radius)
	{
		SetOrbitParameters(Center, Radius, OrbitRotation);
	}

	/**
	 * @brief Sets multiple parameters of the orbit.
	 * @param Radius The new radius of the orbit.
	 * @param Rotation The new rotation of the orbit.
	 */
	void SetOrbitParameters(
		const double& Radius,
		const FRotator& Rotation)
	{
		SetOrbitParameters(OrbitCenter, Radius, Rotation);
	}

	/**
	 * @brief Sets multiple parameters of the orbit.
	 * @param Center The new center of the orbit.
	 * @param Rotation The new rotation of the orbit.
	 */
	void SetOrbitParameters(
		const FVector& Center,
		const FRotator& Rotation)
	{
		SetOrbitParameters(Center, OrbitRadius, Rotation);
	}
#pragma endregion

#pragma region Debug

protected:
	/**
	 * @brief Draws the orbit.
	 * @param DeltaTime The delta time.
	 * @param Color
	 * @param Depth
	 * @param Size
	 */
	void DrawOrbit(
		const double& DeltaTime,
		const FColor& Color,
		const double& Depth = 4,
		const double& Size = 10) const;
#pragma endregion
#pragma endregion
};
