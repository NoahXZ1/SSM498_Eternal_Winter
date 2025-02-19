// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraTarget.h"
#include "GameFramework/Actor.h"
#include "CameraEnemyFollower.generated.h"

/**
 * @brief Follow groups of enemies visible from the player's viewpoint.
 */
UCLASS()
class SSMUNREAL_API ACameraEnemyFollower : public ACameraTarget
{
	GENERATED_BODY()

#pragma region Variables

protected:
	/**
	 * The distance from the player in which targets can be detected.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category = "Auto Target",
		meta=(Units="cm"))
	float AutotargetDistance = 25000;

	/**
	 * The arc in front of the player in which targets are detected.
	 * @remark Default value of PI/6 is 30 degrees.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category = "Auto Target",
		meta=(Units="rad"))
	float DetectionHalfArc = PI / 6;

	/**
	 * The arc in front of the player in which targets are actively snapped
	 * onto.
	 * @remark Default value of PI/36 is 5 degrees.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category = "Auto Target",
		meta=(Units="rad"))
	float ActiveHalfArc = PI / 36;
	
	/**
	 * @brief Whether the follower is currently active.
	 */
	bool bFollowerActive = false;
#pragma endregion

#pragma region Methods
#pragma region Getters / Setters

public:
	[[nodiscard]] bool IsFollowerActive() const
	{
		return bFollowerActive;
	}
#pragma endregion

public:
	/**
	 * @brief Sets default values for this actor's properties.
	 */
	ACameraEnemyFollower();

	/**
	 * @brief Called every frame
	 * @param DeltaTime Time between updates.
	 */
	virtual void Tick(float DeltaTime) override;

protected:
	/**
	 * @brief Called when the game starts or when spawned.
	 */
	virtual void BeginPlay() override;
#pragma endregion
};
