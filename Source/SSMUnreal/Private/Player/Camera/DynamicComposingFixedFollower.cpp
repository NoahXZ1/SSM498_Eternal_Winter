// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/DynamicComposingFixedFollower.h"

// Sets default values
ADynamicComposingFixedFollower::ADynamicComposingFixedFollower()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ADynamicComposingFixedFollower::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADynamicComposingFixedFollower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

