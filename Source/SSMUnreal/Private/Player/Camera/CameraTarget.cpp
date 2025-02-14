// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraTarget.h"

#include "Player/PlayerCharacter.h"

void ACameraTarget::BeginPlay()
{
	Super::BeginPlay();

	CameraManager = nullptr;
	PlayerCharacter = nullptr;

	if (!Owner)
	{
		UE_LOG(LogCameraTargeting, Error, TEXT("Owner not set to a value!"))
		return;
	}

	if ((CameraManager = Cast<APlayerCameraManager>(Owner)) != nullptr)
	{
		UE_LOG(
			LogCameraTargeting,
			Log,
			TEXT(
				"%s: CameraManager set (successful cast to APlayerCameraManager)."
			),
			*GetName());
	}
	else
	{
		UE_LOG(
			LogCameraTargeting,
			Error,
			TEXT(
				"%s: CameraManager NOT set (failed cast to APlayerCameraManager)."
			),
			*GetName());
		return;
	}

	if (!CameraManager->PCOwner || !CameraManager->PCOwner->GetPawn())
	{
		UE_LOG(
			LogCameraTargeting,
			Error,
			TEXT("%s: CameraManager not connected to a player controller."),
			*GetName());
		return;
	}

	if (APlayerCharacter* Player = Cast<APlayerCharacter>(
		CameraManager->PCOwner->GetPawn()))
	{
		PlayerCharacter = Player;
		UE_LOG(
			LogCameraTargeting,
			Log,
			TEXT("%s: Player found and set successfully."),
			*GetName());
	}
	else
	{
		UE_LOG(
			LogCameraTargeting,
			Error,
			TEXT(
				"%s: Pawn controlled by CameraManager is not a APlayerCharacter."
			),
			*GetName());
	}
}
