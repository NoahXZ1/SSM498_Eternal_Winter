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
			TEXT("[%s: %s] CameraManager set; successful cast to %s."),
			*GetClass()->GetName(),
			*GetName(),
			*GetTypeName<APlayerCameraManager>());
	}
	else
	{
		UE_LOG(
			LogCameraTargeting,
			Error,
			TEXT("[%s: %s] CameraManager NOT set; failed cast to %s."),
			*GetClass()->GetName(),
			*GetName(),
			*GetTypeName<APlayerCameraManager>());
		return;
	}

	if (!CameraManager->PCOwner || !CameraManager->PCOwner->GetPawn())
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

	if (APlayerCharacter* Player = Cast<APlayerCharacter>(
		CameraManager->PCOwner->GetPawn()))
	{
		PlayerCharacter = Player;
		UE_LOG(
			LogCameraTargeting,
			Log,
			TEXT("[%s: %s] Player found and set successfully."),
			*GetClass()->GetName(),
			*GetName());
	}
	else
	{
		UE_LOG(
			LogCameraTargeting,
			Error,
			TEXT(
				"[%s: %s] Pawn controlled by CameraManager is not a %s."
			),
			*GetClass()->GetName(),
			*GetName(),
			*GetTypeName<APlayerCharacter>());
	}
}
