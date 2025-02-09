// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraInputFollower.h"

// Sets default values
ACameraInputFollower::ACameraInputFollower()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	Distance = 5;
}

// Called when the game starts or when spawned
void ACameraInputFollower::BeginPlay()
{
	Super::BeginPlay();
	
	UE_LOG(LogInit, Display, TEXT("[CameraInputFollower: %s] Initialized"), *GetName());
}

// Called every frame
void ACameraInputFollower::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	DrawDebugPoint(GetWorld(), GetActorLocation(), 10.0f, FColorList::Copper, true);

	
}

