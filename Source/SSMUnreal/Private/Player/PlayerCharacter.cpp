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

APlayerCharacter* APlayerCharacter::GetPrimaryPlayerCharacter(const UWorld* World)
{
	if (const APlayerController* Control = GEngine->GetFirstLocalPlayerController(World); Control != nullptr)
		return Cast<APlayerCharacter>(Control->GetPawn());
		
	return nullptr;
}

void APlayerCharacter::AcceptSkill(const ESkillType Skill)
{
	switch (Skill)
	{
	case HealthBoost1:
		break;
	case HealthBoost2:
		break;
	case SpeedBoost1:
		break;
	case SpeedBoost2:
		break;
	case DashAbility:
		// DashAbilityEnabled = true;
		break;
	}
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogInit, Log, TEXT("PlayerCharacter initialized"));
}

void APlayerCharacter::PlayerMove(const FInputActionInstance& Instance)
{
	MovementDirection = Instance.GetValue().Get<FVector>();
	UE_LOG(LogInput, Log, TEXT("Recieved move input: %s"), *MovementDirection.ToString());
}

void APlayerCharacter::PlayerJump(const FInputActionInstance& Instance)
{
	// Use the default jumping function that's provided.
	const FVector JumpInput = Instance.GetValue().Get<FVector>();
	if (JumpInput.X > 0)
		Jump();
	else
		StopJumping();

	UE_LOG(LogInput, Log, TEXT("Recieved jump input: %s"), *JumpInput.ToString());
	UE_LOG(LogTemp, Log, TEXT("%s"), *GetPrimaryPlayerCharacter(GetWorld())->GetName())
}

void APlayerCharacter::PlayerLook(const FInputActionInstance& Instance)
{
	const FVector LookInput = Instance.GetValue().Get<FVector>();

	UE_LOG(LogInput, Log, TEXT("Recieved look input: %s"), *LookInput.ToString());
}

// Called every frame
void APlayerCharacter::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);
	CheckJumpInput(DeltaTime);

	if (!MovementDirection.IsNearlyZero())
	{
		// Handle movement.
		FVector CurrentLocation = GetActorLocation();
		const FTransform Transform = GetTransform();
		const FVector WorldMoveDirection = Transform.TransformVector(MovementDirection);

		CurrentLocation += WorldMoveDirection * MovementSpeed * DeltaTime;
		SetActorLocation(CurrentLocation);

		UE_LOG(LogTemp, Log, TEXT("Player Movement: %s"), *(MovementDirection.ToString()));
	}

	if (CanJump())
	{
		// Handle jumping.
		JumpCurrentCount++;
		GetMesh()->AddImpulse(FVector::UpVector * 100000);
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
		PlayerController->GetLocalPlayer());

	Subsystem->ClearAllMappings();
	Subsystem->AddMappingContext(InputMapping, 0);

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	Input->BindAction(IA_Move, ETriggerEvent::Triggered, this, &APlayerCharacter::PlayerMove);
	Input->BindAction(IA_Jump, ETriggerEvent::Triggered, this, &APlayerCharacter::PlayerJump);
	Input->BindAction(IA_Look, ETriggerEvent::Triggered, this, &APlayerCharacter::PlayerLook);

	UE_LOG(LogInit, Log, TEXT("PlayerCharacter input initialized"));
}
