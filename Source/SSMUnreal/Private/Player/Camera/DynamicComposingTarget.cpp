// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/DynamicComposingTarget.h"

// Sets default values
ADynamicComposingTarget::ADynamicComposingTarget()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	// Updates provided by the DynamicComposingCameraManager.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ADynamicComposingTarget::BeginPlay()
{
	Super::BeginPlay();
}

