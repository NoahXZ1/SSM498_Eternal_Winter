// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraMainTarget.h"

#include "Extensions/ActorExt.h"
#include "Extensions/VectorExt.h"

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

	DrawDebugPoint(GetWorld(), GetActorLocation(), 20.0f, FColorList::Orchid, true);

	UE_LOG(LogCameraTargeting, Display,
		   TEXT("[CameraMainTarget: %s] Child Targets Activated:\n\t(self  @ %s)\n\t(enemy @ %s)\n\t(input @ %s)"),
		   *GetName(),
		   *VectorExt::CoordStr(GetActorLocation()),
		   *VectorExt::CoordStr(EnemyFollower->GetActorLocation()),
		   *VectorExt::CoordStr(InputFollower->GetActorLocation()));
}
