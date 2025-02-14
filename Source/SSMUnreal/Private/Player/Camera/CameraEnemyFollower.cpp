// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraEnemyFollower.h"

#include "EngineUtils.h"
#include "Extensions/ShortcutsExt.h"
#include "Extensions/TransformExt.h"
#include "Player/PlayerCharacter.h"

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

	UE_LOG(
		LogInit,
		Display,
		TEXT("[CameraEnemyFollower: %s] Initialized"),
		*GetName());
}

// Called every frame
void ACameraEnemyFollower::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Draw the point in space.
	ShortcutsExt::DrawDebugLocation(
		this,
		FColorList::Coral,
		DeltaTime,
		10,
		4);

	if (!CameraManager || !CameraManager->PCOwner)
	{
		UE_LOG(
			LogCameraTargeting,
			Error,
			TEXT("Invalid or unset CameraManager in '%s'"),
			*GetName());
		return;
	}

	const FVector CamForward = CameraManager->GetCameraRotation().Quaternion().
	                                          GetForwardVector();
	ShortcutsExt::DrawDebugRay(
		GetWorld(),
		PlayerCharacter->GetActorLocation(),
		CamForward.GetSafeNormal() * 250,
		50,
		FColor::Cyan,
		DeltaTime);

	FVector TotalPosition = FVector::ZeroVector;
	int PositionCount = 0;

	for (TActorIterator<AActor> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		if (ActorItr->ActorHasTag("camera_targetable"))
		{
			const FVector ActorLocationRel = ActorItr->GetActorLocation() -
				PlayerCharacter->GetActorLocation();
			const double Theta = FQuat::FindBetweenVectors(
				CamForward,
				ActorLocationRel).GetAngle();
			const bool bInRange = abs(Theta) <= AutotargetHalfArc;

			ShortcutsExt::DrawDebugRay(
				GetWorld(),
				PlayerCharacter->GetActorLocation(),
				ActorLocationRel.GetSafeNormal() * 250,
				50,
				bInRange ? FColor::Green : FColor::Red,
				DeltaTime
			);

			UE_LOG(
				LogCameraTargeting,
				Log,
				TEXT("[Targeting: '%s', (%s)] %s * %s = %f"),
				*ActorItr->GetName(),
				bInRange ? TEXT("In Range") : TEXT("Out Range"),
				*TransformExt::CoordStr(ActorLocationRel),
				*TransformExt::CoordStr(CamForward),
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
