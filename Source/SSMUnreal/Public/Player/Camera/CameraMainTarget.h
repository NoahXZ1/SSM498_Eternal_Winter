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

#pragma region Variables
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sub-Targets")
	ACameraEnemyFollower* EnemyFollower;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sub-Targets")
	ACameraInputFollower* InputFollower;
#pragma endregion
};
