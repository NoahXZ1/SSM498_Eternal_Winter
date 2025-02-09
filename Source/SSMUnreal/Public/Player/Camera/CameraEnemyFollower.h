// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraTarget.h"
#include "GameFramework/Actor.h"
#include "CameraEnemyFollower.generated.h"

/**
 * Follow groups of enemies visible from the player's viewpoint.
 */
UCLASS()
class SSMUNREAL_API ACameraEnemyFollower : public ACameraTarget
{
	GENERATED_BODY()

#pragma region Methods

public:
	// Sets default values for this actor's properties
	ACameraEnemyFollower();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
#pragma endregion

#pragma region Variables

protected:
	/**
	 * The distance from the player in which targets can be detected.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Auto Target", meta=(Units="cm"))
	float AutotargetDistance = 25000;

	/**
	 * The arc in front of the player in which targets are detected.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Auto Target", meta=(Units="rad"))
	float AutotargetHalfArc = 0.523598775598; // < pi / 6 = 30 degrees
#pragma endregion
};
