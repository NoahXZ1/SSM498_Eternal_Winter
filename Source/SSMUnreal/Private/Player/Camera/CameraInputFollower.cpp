// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraInputFollower.h"

#include "Player/PlayerCharacter.h"

// Sets default values
ACameraInputFollower::ACameraInputFollower()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

// Called when the game starts or when spawned
void ACameraInputFollower::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogInit, Verbose, TEXT("[CameraInputFollower: %s] Initialized"), *GetName());
}

// Called every frame
void ACameraInputFollower::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Handle looking.
	const FVector LookInput = PlayerCharacter->GetLookInput(); 
	FRotator Rotation = GetActorRotation();
	Rotation.Yaw += LookInput.X;
	Rotation.Pitch += LookInput.Y;
	SetActorRotation(Rotation);

	// Slide it along the new forward angle.
	SetActorLocation(PlayerCharacter->GetActorLocation() + Rotation.Vector() * Distance);

	// Draw the point in space.
	DrawDebugPoint(GetWorld(), GetActorLocation(), 10.0f, FColorList::Copper, false, DeltaTime);
}
