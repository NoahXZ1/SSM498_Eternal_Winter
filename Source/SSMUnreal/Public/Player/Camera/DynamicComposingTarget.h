// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DynamicComposingTarget.generated.h"

/**
 * A target that's the average between the DynamicComposingFixedFollower and DynamicComposingEnemyFollower. If the arc
 * distance between the fix and enemy follower is too great, then always be fixed to target.
 */
UCLASS()
class SSMUNREAL_API ADynamicComposingTarget : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADynamicComposingTarget();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
