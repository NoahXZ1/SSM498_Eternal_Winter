// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/CameraInputFollower.h"

#include "Extensions/VectorExt.h"
#include "Player/PlayerCharacter.h"

// Sets default values
ACameraInputFollower::ACameraInputFollower()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

// Called when the game starts or when spawned
void ACameraInputFollower::BeginPlay()
{
	Super::BeginPlay();

	APlayerCharacter::GetPrimaryPlayerCharacter(GetWorld())->
		LookInputUpdated.BindUObject(this, &ACameraInputFollower::AcceptInput);
	UE_LOG(LogInit, Display, TEXT("[CameraInputFollower: %s] Initialized"), *GetName());
}

void ACameraInputFollower::AcceptInput(const FVector& LookInput)
{
	this->LookInput = LookInput;
	UE_LOG(LogCameraTargeting, Log, TEXT("Input Recieved: %s"), *VectorExt::CoordStr(LookInput))
}

// Called every frame
void ACameraInputFollower::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	DrawDebugPoint(GetWorld(), GetActorLocation(), 10.0f, FColorList::Copper, true);
}
