// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraMainTarget.h"

#include "VectorTypes.h"
#include "VectorUtil.h"
#include "Extensions/ActorExt.h"
#include "Extensions/ShortcutsExt.h"
#include "Extensions/TransformExt.h"
#include "Player/PlayerCharacter.h"

// Sets default values
ACameraMainTarget::ACameraMainTarget(): EnemyFollower(nullptr),
                                        InputFollower(nullptr)
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

// Called when the game starts or when spawned
void ACameraMainTarget::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(
		LogInit,
		Display,
		TEXT("[CameraMainTarget: %s] Initialized"),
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

	// Set up follower location variables, relative to the player.
	const FVector Center = PlayerCharacter->GetActorLocation();
	const FVector EnemyLoc = EnemyFollower->GetActorLocation() - Center;
	const FVector InputLoc = InputFollower->GetActorLocation() - Center;
	SetCenter(Center);

	// Gets the target location to put this camera target.
	const FVector TargetLocation =
		FQuat::FindBetweenVectors(EnemyLoc, InputLoc).GetAngle() >
		MaxTargetSeparation
			? InputLoc
			: UE::Geometry::Lerp(InputLoc, EnemyLoc, EnemyWeight);

	// Calculate the rotations required to place the target at TargetLocation,
	// and interpolate.
	const FQuat TargetRotation = TargetLocation.ToOrientationQuat();
	const FQuat CurrentRotation = GetActorQuat();
	const double DeltaTheta = abs(
		CurrentRotation.AngularDistance(TargetRotation));
	const double MaxDeltaTheta = RotationRate * DeltaTime;
	const double ThetaRatio = DeltaTime / MaxDeltaTheta;

	// Lerp between the Current and Target rotations. Alpha is calculated as the
	// ratio between the actual rotation and the maximum rotation.
	const FQuat CalculatedRotation = FQuat::FastLerp(
		CurrentRotation,
		TargetRotation,
		UE::Geometry::VectorUtil::Clamp<double>(ThetaRatio, 0, 1));

	UE_LOG(
		LogCameraTargeting,
		Log,
		TEXT("Ratio: (%f / %f) = %f"),
		DeltaTheta,
		MaxDeltaTheta,
		ThetaRatio);

	SetTheta(CalculatedRotation.GetNormalized());
	PlayerCharacter->SetLookAtPoint(GetActorLocation());

	// Draw all targets in space and log positions.
	// Draw the point in space.
	ShortcutsExt::DrawDebugLocation(
		this,
		FColorList::BrightGold,
		DeltaTime,
		25,
		1);

	UE_LOG(
		LogCameraTargeting,
		Verbose,
		TEXT(
			"[CameraMainTarget: %s] Child Targets Activated:\n\t(self  @ %s)\n\t(enemy @ %s)\n\t(input @ %s)"
		),
		*GetName(),
		*TransformExt::CoordStr(GetActorLocation()),
		*TransformExt::CoordStr(EnemyFollower->GetActorLocation()),
		*TransformExt::CoordStr(InputFollower->GetActorLocation()));
}
