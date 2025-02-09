// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraTarget.h"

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
		}
		else
		{
			UE_LOG(LogInit, Error, TEXT("Owner not of type APlayerCameraManager!"));
		}
	}
	else
	{
		UE_LOG(LogInit, Error, TEXT("Owner not set to a value!"))
		CameraManager = nullptr;
	}
}
