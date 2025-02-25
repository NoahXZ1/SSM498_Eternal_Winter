// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/RCActorSpawner.h"

#include "Extensions/TransformExt.h"


// Sets default values
ARCActorSpawner::ARCActorSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ARCActorSpawner::BeginPlay()
{
	Super::BeginPlay();

	for (int i = 0; i < Count; ++i)
	{
		const FVector SpawnLocation = GetActorLocation() +
			TransformExt::ToVector3(FMath::RandPointInCircle(SpawnRadius));
		GetWorld()->SpawnActor(ToSpawn, &SpawnLocation);
	}
}
