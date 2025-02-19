// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/CameraInputFollower.h"

#include "Extensions/ShortcutsExt.h"
#include "Extensions/TransformExt.h"
#include "Player/PlayerCharacter.h"

ACameraInputFollower::ACameraInputFollower()
{
	// Set this actor to call Tick() every frame.  You can turn this off to
	// improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

void ACameraInputFollower::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(
		LogInit,
		Verbose,
		TEXT("[CameraInputFollower: %s] Initialized"),
		*GetName());
}

// Called every frame
void ACameraInputFollower::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);
	SetCenter(PlayerCharacter->GetActorLocation());

	// Handle looking.
	const FVector LookInput = PlayerCharacter->GetLookInput();
	FRotator Rotation = GetActorRotation();
	Rotation.Yaw += LookInput.X;
	Rotation.Pitch = FMath::Clamp(
		Rotation.Pitch - LookInput.Y,
		CameraManager->ViewPitchMin,
		CameraManager->ViewPitchMax);

	// Slide it along the new forward angle.
	SetTheta(Rotation);

	// Draw the point in space.
	UE_LOG(
		LogCameraTargeting,
		VeryVerbose,
		TEXT("[%s: %s] Input: %s"),
		*GetClass()->GetName(),
		*GetName(),
		*TransformExt::CoordStr(LookInput));

	ShortcutsExt::DrawDebugLocation(
		this,
		FColorList::Copper,
		DeltaTime,
		10,
		4);
}
