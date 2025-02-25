// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RCActorSpawner.generated.h"

/**
 * @brief A spawner for actors.
 */
UCLASS()
class SSMUNREAL_API ARCActorSpawner : public AActor
{
	GENERATED_BODY()

public:
	/**
	 * @brief How many things to spawn?
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int Count = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	double SpawnRadius = 0.5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	UClass* ToSpawn = nullptr;
#pragma region Methods

public:
	// Sets default values for this actor's properties
	ARCActorSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
#pragma endregion
};
