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
	
public:	
	// Sets default values for this actor's properties
	ACameraInputFollower();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
