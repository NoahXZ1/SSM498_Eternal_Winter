// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraTarget.h"
#include "GameFramework/Actor.h"
#include "CameraInputFollower.generated.h"

/**
 * Follows the camera input.
 */
UCLASS()
class SSMUNREAL_API ACameraInputFollower : public ACameraTarget
{
	GENERATED_BODY()

#pragma region Methods

public:
	/**
	 * @brief Sets default values for this actor's properties.
	 */
	ACameraInputFollower();

	/**
	 * @brief Called every frame.
	 * @param DeltaTime Time between updates.
	 */
	virtual void Tick(float DeltaTime) override;

protected:
	/**
	 * @brief Called when the game starts or when spawned.
	 */
	virtual void BeginPlay() override;

#pragma endregion

#pragma region Variables
#pragma region Members
	/**
	 * @brief Distance from the player to the follower, in meters.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", Meta = (Units="m"))
	float Distance = 1000;

#pragma endregion
#pragma endregion
};
