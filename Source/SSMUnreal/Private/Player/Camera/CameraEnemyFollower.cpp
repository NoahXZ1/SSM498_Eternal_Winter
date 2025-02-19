// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/CameraEnemyFollower.h"

#include "EngineUtils.h"
#include "Extensions/ShortcutsExt.h"
#include "Extensions/TransformExt.h"
#include "Player/PlayerCharacter.h"

ACameraEnemyFollower::ACameraEnemyFollower()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

void ACameraEnemyFollower::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(
		LogInit,
		Verbose,
		TEXT("[%s: %s] Initialized"),
		*GetClass()->GetName(),
		*GetName());
}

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
				VeryVerbose,
				TEXT("[%s: %s] [Targeting: '%s', (%s)] %s * %s = %f"),
				*GetClass()->GetName(),
				*GetName(),
				*ActorItr->GetName(),
				TF_CUST(bInRange, "In Range", "Out Range"),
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

	UE_LOG(
		LogTemp,
		Log,
		TEXT("[%s: %s] Positions: %d"),
		*GetClass()->GetName(),
		*GetName(),
		PositionCount);

	if (PositionCount > 0)
	{
		SetActorLocation(TotalPosition / PositionCount);
		bFollowerActive = true;
	}
	else
	{
		bFollowerActive = false;
	}
}
