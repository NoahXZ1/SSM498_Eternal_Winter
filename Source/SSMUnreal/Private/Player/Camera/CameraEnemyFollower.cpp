// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraEnemyFollower.h"

#include "EngineUtils.h"
#include "Extensions/VectorExt.h"
#include "Player/PlayerCharacter.h"
#include "Player/Camera/CameraMainTarget.h"
#include "Player/Camera/DynamicComposingCameraManager.h"

// Sets default values
ACameraEnemyFollower::ACameraEnemyFollower()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

// Called when the game starts or when spawned
void ACameraEnemyFollower::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogInit, Display, TEXT("[CameraEnemyFollower: %s] Initialized"), *GetName());
}

// Called every frame
void ACameraEnemyFollower::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	DrawDebugPoint(GetWorld(), GetActorLocation(), 10.0f, FColorList::Coral, true);

	if (!CameraManager || !CameraManager->PCOwner)
	{
		UE_LOG(LogCameraTargeting, Error, TEXT("Invalid or unset CameraManager in '%s'"), *GetName());
		return;
	}

	const FVector PlayerForward = PlayerCharacter->GetActorForwardVector();
	FVector TotalPosition = FVector::ZeroVector;
	int PositionCount = 0;

	for (TActorIterator<AActor> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		if (ActorItr->ActorHasTag("camera_targetable"))
		{
			const FVector ActorLocationRel = PlayerCharacter->GetActorLocation() - ActorItr->GetActorLocation();
			const double Theta = FQuat::FindBetweenVectors(-PlayerForward, ActorLocationRel).GetAngle();
			const bool bInRange = abs(Theta) <= AutotargetHalfArc;

			UE_LOG(LogCameraTargeting, Log, TEXT("[Targeting: '%s', (%s)] %s * %s = %f"),
			       *ActorItr->GetName(),
			       bInRange ? TEXT("In Range") : TEXT("Out Range"),
			       *VectorExt::CoordStr(ActorLocationRel),
			       *VectorExt::CoordStr(PlayerForward),
			       Theta);

			if (bInRange)
			{
				TotalPosition += ActorItr->GetActorLocation();
				PositionCount++;
			}
		}
	}

	if (PositionCount > 0)
	{
		SetActorLocation(TotalPosition / PositionCount);
	}
}
