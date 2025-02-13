// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraMainTarget.h"

#include "Extensions/ActorExt.h"
#include "Extensions/ShortcutsExt.h"
#include "Extensions/TransformExt.h"
#include "Player/PlayerCharacter.h"

// Sets default values
ACameraMainTarget::ACameraMainTarget(): EnemyFollower(nullptr), InputFollower(nullptr)
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

// Called when the game starts or when spawned
void ACameraMainTarget::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogInit, Display, TEXT("[CameraMainTarget: %s] Initialized"), *GetName());

	EnemyFollower = ActorExt::SpawnActor<ACameraEnemyFollower>(CameraManager, "Enemy Follower");
	InputFollower = ActorExt::SpawnActor<ACameraInputFollower>(CameraManager, "Input Follower");
	AddTickPrerequisiteActor(EnemyFollower);
	AddTickPrerequisiteActor(InputFollower);
}

void ACameraMainTarget::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);
	SetCenter(PlayerCharacter->GetActorLocation());

	const FVector EnemyLoc = EnemyFollower->GetActorLocation();
	const FVector InputLoc = InputFollower->GetActorLocation();
	const double Delta = acos(FVector::DotProduct(EnemyLoc, InputLoc) / (EnemyLoc.Length() * InputLoc.Length()));
	FVector TargetLoc;
	

	if (Delta > MaxTargetSeparation)
	{
		// Only follow the input loc.
		TargetLoc = InputLoc;
	}
	else
	{
		TargetLoc = (EnemyLoc + InputLoc) / 2.0f;
	}

	// const FTransform PlayerTransform = PlayerCharacter->GetActorTransform();
	// TargetLoc = PlayerTransform.InverseTransformPosition(TargetLoc);
	// TargetLoc = TargetLoc.GetSafeNormal() * DistanceToPlayer;
	// TargetLoc = PlayerTransform.TransformPosition(TargetLoc);
	SetCenter(TargetLoc); // < DEBUG VAR
	PlayerCharacter->SetLookAtPoint(TargetLoc);

	// Draw all targets in space and log positions.
	// Draw the point in space.
	ShortcutsExt::DebugDrawLocation(this, FColorList::Orchid, DeltaTime);
	UE_LOG(LogCameraTargeting, Log,
	       TEXT("[CameraMainTarget: %s] Child Targets Activated:\n\t(self  @ %s)\n\t(enemy @ %s)\n\t(input @ %s)"),
	       *GetName(),
	       *TransformExt::CoordStr(GetActorLocation()),
	       *TransformExt::CoordStr(EnemyFollower->GetActorLocation()),
	       *TransformExt::CoordStr(InputFollower->GetActorLocation()));
}
