// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DynamicComposingEnemyFollower.generated.h"

/**
 * Follow groups of enemies visible from the player's viewpoint.
 */
UCLASS()
class SSMUNREAL_API ADynamicComposingEnemyFollower : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADynamicComposingEnemyFollower();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
