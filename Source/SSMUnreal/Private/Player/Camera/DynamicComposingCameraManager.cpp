// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/DynamicComposingCameraManager.h"

#include "Extensions/ActorExt.h"
#include "Player/Camera/CameraMainTarget.h"

ADynamicComposingCameraManager::ADynamicComposingCameraManager()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	TargetMain = nullptr;
	PlayerCharacter = nullptr;
}

void ADynamicComposingCameraManager::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(
		LogInit,
		Display,
		TEXT("Dynamic composing camera manager begin play"));

	TargetMain = ActorExt::SpawnActor<ACameraMainTarget>(
		this,
		"CameraMainTarget");
	AddTickPrerequisiteActor(TargetMain);

	if (!PCOwner || !PCOwner->GetPawn())
	{
		UE_LOG(
			LogCameraTargeting,
			Error,
			TEXT("[%s: %s] CameraManager not connected to a %s."),
			*GetClass()->GetName(),
			*GetName(),
			*GetTypeName<APawn>());
		return;
	}

	PlayerCharacter = APlayerCharacter::CastFromPawn(PCOwner->GetPawn());
}

void ADynamicComposingCameraManager::Tick(const float DeltaSeconds)
{
	// Super::Tick(DeltaSeconds);

	if (PlayerCharacter)
	{
		// Handle looking.
		const FVector LookAtPoint = PlayerCharacter->GetLookAtPoint();
		const FVector PlayerLocation = PlayerCharacter->GetActorLocation();
		const FRotator LookRotator = (LookAtPoint - PlayerLocation).
			ToOrientationRotator();

		FRotator Rotation = PlayerCharacter->GetCameraGimbleRotation();
		Rotation.Yaw = LookRotator.Yaw;
		Rotation.Pitch = FMath::ClampAngle(
			LookRotator.Pitch,
			ViewPitchMin,
			ViewPitchMax);

		PlayerCharacter->SetCameraGimbleRotation(Rotation);
	}
}
