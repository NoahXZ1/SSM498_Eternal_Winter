// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/PlayerCharacter.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame. You can turn this off to
	// improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Player Camera"));
	Camera->SetupAttachment(RootComponent);
	Camera->bUsePawnControlRotation = true;

	MovementSpeed = 100;
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogInit, Log, TEXT("PlayerCharacter initialized"));
}

void APlayerCharacter::Move(const FInputActionInstance &Instance)
{
	MovementDirection = Instance.GetValue().Get<FVector>().RotateAngleAxis(GetActorRotation().Euler().Z, FVector::UpVector);
	UE_LOG(LogInput, Log,
		   TEXT("Actor rotation: %s Vector movement: %s"),
		   *GetActorRotation().Euler().ToCompactString(),
		   *MovementDirection.ToCompactString());
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector Location = GetActorLocation();

	Location += MovementDirection * (DeltaTime * MovementSpeed);
	SetActorLocation(Location);
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent *PlayerInputComponent)
{
	APlayerController *PlayerController = Cast<APlayerController>(GetController());

	UEnhancedInputLocalPlayerSubsystem *Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());

	Subsystem->ClearAllMappings();
	Subsystem->AddMappingContext(InputMapping, 0);

	UEnhancedInputComponent *Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	Input->BindAction(IA_Move, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);

	UE_LOG(LogInit, Log, TEXT("PlayerCharacter input initialized"));
}
