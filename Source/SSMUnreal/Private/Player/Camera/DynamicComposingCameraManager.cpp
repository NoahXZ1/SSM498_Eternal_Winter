// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/DynamicComposingCameraManager.h"

#include "Extensions/ActorExt.h"
#include "Player/Camera/CameraMainTarget.h"

ADynamicComposingCameraManager::ADynamicComposingCameraManager(): TargetMain(nullptr)
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

void ADynamicComposingCameraManager::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogInit, Display, TEXT("Dynamic composing camera manager begin play"));
	
	TargetMain = ActorExt::SpawnActor<ACameraMainTarget>(this, "CameraMainTarget");
	// ViewTarget.SetNewTarget(TargetMain);
}
