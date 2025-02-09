// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/DynamicComposingCameraManager.h"

#include "Extensions/ActorExt.h"
#include "Kismet/GameplayStatics.h"
#include "Math/Quat.h"
#include "Player/PlayerCharacter.h"
#include "Player/Camera/CameraMainTarget.h"

ADynamicComposingCameraManager::ADynamicComposingCameraManager(): TargetMain(nullptr)
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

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
