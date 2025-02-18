// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraEnemyFollower.h"
#include "CameraInputFollower.h"
#include "CameraOrbitalTarget.h"
#include "GameFramework/Actor.h"
#include "CameraMainTarget.generated.h"

/**
 * A target that's the average between the CameraInputFollower and CameraEnemyFollower. If the arc distance between the
 * fix and enemy follower is too great, then always be fixed to target.
 */
UCLASS()
class SSMUNREAL_API ACameraMainTarget : public ACameraOrbitalTarget
{
	GENERATED_BODY()

#pragma region Methods

public:
	/**
	 * @brief Sets default values for this actor's properties.
	 */
	ACameraMainTarget();

protected:
	/**
	 * @brief Called when the game starts or when spawned.
	 */
	virtual void BeginPlay() override;

	/**
	 * @brief Regular updates for the target.
	 * @param DeltaTime Time between game ticks.
	 */
	virtual void Tick(float DeltaTime) override;
#pragma endregion

#pragma region Getters

public:
	/**
	 * @return The EnemyFollower.
	 */
	const ACameraEnemyFollower* GetEnemyFollower() const
	{
		return EnemyFollower;
	}

	/**
	 * @return The InputFollower. 
	 */
	const ACameraInputFollower* GetInputFollower() const
	{
		return InputFollower;
	}
#pragma endregion

#pragma region Variables

protected:
	/**
	 * @brief The CameraTarget that follows some enemy.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sub-Targets")
	ACameraEnemyFollower* EnemyFollower;

	/**
	 * @brief The CameraTarget that follows the player's input.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sub-Targets")
	ACameraInputFollower* InputFollower;

	/**
	 * @brief The rate of rotation, in radians per second, of the camera main
	 * target. This is the maximum rate of rotation. 
	 */
	UPROPERTY(
		VisibleAnywhere,
		BlueprintReadOnly,
		Category = "Sub-Targets",
		meta=(Units="rad/s"))
	double RotationRate = PI / 16; 

	/**
	 * @brief Maximum angular distance between the enemy and input followers. If
	 * the distance is larger than this, only follow the input follower.
	 * @remark Default value is about pi / 6 radians.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category = "Sub-Targets",
		meta=(Units="rad"))
	double MaxTargetSeparation = 0.5236;

	/**
	 * @brief How much "weight" should we give to the enemy follower? Higher
	 * values means that the enemy follower is followed more closely. 
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category = "Sub-Targets",
		meta=(ClampMin="0.0", ClampMax="1.0"))
	double EnemyWeight = 0.25;
#pragma endregion
};
