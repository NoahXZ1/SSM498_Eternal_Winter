// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/CameraMainTarget.h"

#include "VectorTypes.h"
#include "Extensions/ActorExt.h"
#include "Extensions/NumberExt.h"
#include "Extensions/TransformExt.h"
#include "Player/PlayerCharacter.h"

ACameraMainTarget::ACameraMainTarget()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	EnemyFollower = nullptr;
	InputFollower = nullptr;
}

void ACameraMainTarget::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(
		LogInit,
		Verbose,
		TEXT("[%s: %s] Initialized"),
		*GetClass()->GetName(),
		*GetName());

	EnemyFollower = ActorExt::SpawnActor<ACameraEnemyFollower>(
		CameraManager,
		"Enemy Follower");
	InputFollower = ActorExt::SpawnActor<ACameraInputFollower>(
		CameraManager,
		"Input Follower");
	AddTickPrerequisiteActor(EnemyFollower);
	AddTickPrerequisiteActor(InputFollower);
}

void ACameraMainTarget::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	SetActorLocation(InputFollower->GetActorLocation());
	PlayerCharacter->SetLookAtPoint(GetActorLocation());

	// // Set up follower location variables, relative to the player.
	// const FVector Center = PlayerCharacter->GetActorLocation();
	// const FVector EnemyLoc = EnemyFollower->GetActorLocation() - Center;
	// const FVector InputLoc = InputFollower->GetActorLocation() - Center;
	//
	// // Gets the target location to put this camera target.
	// const FVector TargetLocation = EnemyFollower->IsFollowerActive()
	// 		? InputLoc
	// 		: UE::Geometry::Lerp(InputLoc, EnemyLoc, EnemyWeight);
	//
	// // Calculate the rotations required to place the target at TargetLocation,
	// // and interpolate.
	// const FQuat TargetQuat = TargetLocation.ToOrientationQuat();
	// const FQuat CurrentQuat = GetActorQuat();
	// const double TargetDeltaTheta = abs(
	// 	CurrentQuat.AngularDistance(TargetQuat));
	// const double MaxDeltaTheta = RotationRate * DeltaTime;
	// const double ThetaRatio = MaxDeltaTheta / TargetDeltaTheta;
	//
	// // Lerp between the Current and Target rotations. Alpha is calculated as the
	// // ratio between the actual rotation and the maximum rotation.
	// const FQuat CalculatedRotation = FQuat::FastLerp(
	// 	CurrentQuat,
	// 	TargetQuat,
	// 	NumberExt::Clamp01(ThetaRatio));
	//
	// UE_LOG(
	// 	LogCameraTargeting,
	// 	VeryVerbose,
	// 	TEXT("[%s: %s] Ratio: (%f / %f) = %f"),
	// 	*GetClass()->GetName(),
	// 	*GetName(),
	// 	TargetDeltaTheta,
	// 	MaxDeltaTheta,
	// 	ThetaRatio);
	//
	// SetOrbitParameters(Center, CalculatedRotation.Rotator());
	// PlayerCharacter->SetLookAtPoint(GetActorLocation());
	//
	// // Draw all targets in space and log positions.
	// // Draw the point in space.
	// DrawOrbit(DeltaTime, FColorList::BrightGold, 1, 25);
	//
	// UE_LOG(
	// 	LogCameraTargeting,
	// 	VeryVerbose,
	// 	TEXT(
	// 		"[%s: %s] Child Targets Activated:\n"
	// 		"\t(self  @ %s)\n"
	// 		"\t(enemy @ %s)\n"
	// 		"\t(input @ %s)"
	// 	),
	// 	*GetClass()->GetName(),
	// 	*GetName(),
	// 	*TransformExt::CoordStr(GetActorLocation()),
	// 	*TransformExt::CoordStr(EnemyFollower->GetActorLocation()),
	// 	*TransformExt::CoordStr(InputFollower->GetActorLocation()));
}
