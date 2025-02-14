// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraOrbitalTarget.h"
#include "GameFramework/Actor.h"
#include "CameraInputFollower.generated.h"

/**
 * @brief Follows the camera input.
 */
UCLASS()
class SSMUNREAL_API ACameraInputFollower : public ACameraOrbitalTarget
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
};
