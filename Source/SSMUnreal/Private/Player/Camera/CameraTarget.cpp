// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraTarget.h"

#include "Player/PlayerCharacter.h"

void ACameraTarget::BeginPlay()
{
	Super::BeginPlay();

	if (Owner)
	{
		if (Owner->IsA<APlayerCameraManager>())
		{
			CameraManager = Cast<APlayerCameraManager>(Owner);
		}
		else if (Owner->IsA<ACameraTarget>())
		{
			CameraManager = Cast<ACameraTarget>(Owner)->CameraManager;

			UE_CLOG(!CameraManager, LogCameraTargeting, Warning, TEXT("CameraManager not set in '%s'"), *CameraManager->GetName());
		}
		else
		{
			UE_LOG(LogCameraTargeting, Error, TEXT("Owner not of type APlayerCameraManager!"));
			CameraManager = nullptr;
		}

		if (CameraManager && CameraManager->PCOwner)
		{
			if (APlayerCharacter* Player = Cast<APlayerCharacter>(CameraManager->PCOwner->GetPawn()))
			{
				PlayerCharacter = Player;
			}
			else
			{
				UE_LOG(LogCameraTargeting, Error, TEXT("Pawn controlled by CameraManager is not a APlayerCharacter."))
				PlayerCharacter = nullptr;
			}
		}
		else
		{
			UE_LOG(LogCameraTargeting, Error, TEXT("CameraManager is not managing anything."))
			PlayerCharacter = nullptr;
		}
	}
	else
	{
		UE_LOG(LogInit, Error, TEXT("Owner not set to a value!"))
		CameraManager = nullptr;
	}
}
