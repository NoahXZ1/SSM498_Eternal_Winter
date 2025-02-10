// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraEnemyFollower.h"
#include "CameraInputFollower.h"
#include "CameraTarget.h"
#include "GameFramework/Actor.h"
#include "CameraMainTarget.generated.h"

/**
 * A target that's the average between the CameraInputFollower and CameraEnemyFollower. If the arc distance between the
 * fix and enemy follower is too great, then always be fixed to target.
 */
UCLASS()
class SSMUNREAL_API ACameraMainTarget : public ACameraTarget
{
	GENERATED_BODY()

#pragma region Methods

public:
	// Sets default values for this actor's properties
	ACameraMainTarget();

protected:
	// Called when the game starts or when spawned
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
	const ACameraEnemyFollower* GetEnemyFollower() const { return EnemyFollower; }

	/**
	 * @return The InputFollower. 
	 */
	const ACameraInputFollower* GetInputFollower() const { return InputFollower; }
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
	 * @brief Maximum distance between the enemy and input followers. If the distance is larger than this, only follow
	 * the input follower.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sub-Targets", meta=(Units="rad"))
	float MaxTargetSeparation = 0.2618f;	// pi / 12 radians

	/**
	 * @brief Distance from the player to this object.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sub-Targets")
	float DistanceToPlayer = 1000;
#pragma endregion
};
