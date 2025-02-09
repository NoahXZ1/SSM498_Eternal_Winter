// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/DynamicComposingCameraManager.h"

#include "Extensions/ActorExt.h"
#include "Math/Quat.h"
#include "Player/Camera/CameraMainTarget.h"

void ADynamicComposingCameraManager::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogInit, Display, TEXT("Dynamic composing camera manager begin play"));

	TargetMain = ActorExt::SpawnActor<ACameraMainTarget>(this, "CameraMainTarget");

	ViewTarget.SetNewTarget(TargetMain);
}

void ADynamicComposingCameraManager::UpdateCamera(const float DeltaTime)
{
	Super::UpdateCamera(DeltaTime);
}
