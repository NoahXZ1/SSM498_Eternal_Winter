// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/PlayerCharacter.h"

#include "EnhancedInputComponent.h"
#include "Extensions/ShortcutsExt.h"
#include "Extensions/TransformExt.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame. You can turn this off to
	// improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create components.
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Player Camera"));
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));

	// Attach components.
	GetMesh()->SetupAttachment(RootComponent);
	SpringArm->SetupAttachment(GetMesh());
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

	// Assign variables for components/
	Camera->bUsePawnControlRotation = true;
	SpringArm->SetRelativeLocationAndRotation(
		FVector(0.0f, 0.0f, 50.0f),
		FRotator(-60.0f, 0.0f, 0.0f));
	SpringArm->TargetArmLength = 400.f;
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 3.0f;

	GetCharacterMovement()->bOrientRotationToMovement = true;

	AutoPossessPlayer = EAutoReceiveInput::Player0;
}

APlayerCharacter* APlayerCharacter::GetPrimaryPlayerCharacter(
	const UWorld* World)
{
	if (const APlayerController* Control = GEngine->
		GetFirstLocalPlayerController(World); Control != nullptr)
		return Cast<APlayerCharacter>(Control->GetPawn());

	return nullptr;
}

APlayerCharacter* APlayerCharacter::CastFromPawn(APawn* InPawn)
{
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(InPawn))
	{
		UE_LOG(
			LogPlayerManagement,
			Log,
			TEXT("[%s: %s] Player found and set successfully."),
			*InPawn->GetClass()->GetName(),
			*InPawn->GetName());
		return Player;
	}

	UE_LOG(
		LogPlayerManagement,
		Error,
		TEXT(
			"[%s: %s] Pawn controlled by CameraManager is not a %s."
		),
		*InPawn->GetClass()->GetName(),
		*InPawn->GetName(),
		*GetTypeName<APlayerCharacter>());
	return nullptr;
}

bool APlayerCharacter::ShouldPlayAttackAnim() const
{
	return AttackState != EAttackState::NoWeapon;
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
		bDashAbilityEnabled = true;
		break;
	}
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogInit, Verbose, TEXT("PlayerCharacter initialized"));
}

void APlayerCharacter::PlayerMove(const FInputActionInstance& Instance)
{
	MoveInput = Instance.GetValue().Get<FVector>();

	// const FRotator LookRotator = FRotator(
	// 	0,
	// 	SpringArm->GetComponentRotation().Yaw,
	// 	0);
	// GetCharacterMovement()->AddInputVector(LookRotator.RotateVector(MoveInput));
	//
	// UE_LOG(
	// 	LogInput,
	// 	VeryVerbose,
	// 	TEXT("Recieved move input: %s"),
	// 	*MoveInput.ToString());
	//
	// // Update movement flags.
	// if (!MoveInput.IsNearlyZero())
	// {
	// 	MoveState = EMoveState::Walk;
	// }
}

void APlayerCharacter::PlayerJump(const FInputActionInstance& Instance)
{
	// Use the default jumping function that's provided.
	const bool JumpInput = Instance.GetValue().Get<bool>();
	if (JumpInput)
		Jump();
	else
		StopJumping();

	UE_LOG(
		LogInput,
		VeryVerbose,
		TEXT("Recieved jump input: %s"),
		TF_TEXT(JumpInput));

	if (JumpInput && CanJump())
	{
		// Handle jumping.
		Jump();
		UE_LOG(LogInput, Verbose, TEXT("Performing jump"));
	}
}

void APlayerCharacter::PlayerLook(const FInputActionInstance& Instance)
{
	LookInput = Instance.GetValue().Get<FVector>();
	LookInput *= TransformExt::ToVector3(CameraSensitivity);
	UE_LOG(
		LogInput,
		VeryVerbose,
		TEXT("Recieved look input: %s"),
		*LookInput.ToString());
}

void APlayerCharacter::PlayerDash(const FInputActionInstance& Instance)
{
	if (bDashAbilityEnabled)
	{
		const bool DashInput = Instance.GetValue().Get<bool>();

		UE_LOG(
			LogInput,
			VeryVerbose,
			TEXT("Recieved dash input: %s"),
			TF_TEXT(DashInput));

		if (DashInput && CanDash())
		{
			// Do dash.
			const FVector DashDirection =
				MoveInput.IsNearlyZero()
					? GetActorForwardVector()
					: GetTransform().TransformVector(MoveInput);

			LaunchCharacter(DashDirection * DashImpulse, true, true);
			DashTime = DashCooldown;
			UE_LOG(LogInput, Verbose, TEXT("Dash successful"));
		}
	}
}

void APlayerCharacter::PlayerSlide(const FInputActionInstance& Instance)
{
	UE_CLOG(
		!GetCharacterMovement()->CanEverCrouch(),
		LogInput,
		Error,
		TEXT("Trying to crouch while crouching is disabled."));

	if (Instance.GetValue().Get<bool>())
	{
		double CurrentSpeed;
		FVector CurrentMoveDirection;
		GetCharacterMovement()->Velocity.ToDirectionAndLength(
			CurrentMoveDirection,
			CurrentSpeed);

		UE_LOG(
			LogInput,
			Display,
			TEXT("Recieved slide input: "));

		if (CurrentSpeed >= MinSlideSpeed)
		{
			// Do a slide.
			LaunchCharacter(CurrentMoveDirection * SlideImpulse, false, false);
		}
		else
		{
			if (bIsCrouched) UnCrouch();
			else Crouch();

			UE_LOG(
				LogInput,
				Display,
				TEXT("Crouch status updated: "
					"crouch status = %s, "
					"can crouch = %s"),
				TF_TEXT(bIsCrouched),
				TF_TEXT(CanCrouch()));
		}
	}
}

void APlayerCharacter::PlayerAttackPrimary(const FInputActionInstance& Instance)
{
	if (Instance.GetValue().Get<bool>())
	{
		AttackState |= EAttackState::Primary;
	}
	else
	{
		AttackState &= ~EAttackState::Primary;
	}
}

void APlayerCharacter::PlayerAttackSecondary(
	const FInputActionInstance& Instance)
{
	if (Instance.GetValue().Get<bool>())
	{
		AttackState |= EAttackState::Secondary;
	}
	else
	{
		AttackState &= ~EAttackState::Secondary;
	}
}

// Called every frame
void APlayerCharacter::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);
	CheckJumpInput(DeltaTime);

	if (bDashAbilityEnabled && DashTime > 0)
	{
		// Handle dashing cooldown.
		DashTime -= DeltaTime;
	}

	// // Reset movement flags.
	// MoveState = EMoveState::Idle;
	// AttackState = EAttackState::NoWeapon;

	// Update anim variables.
	TransformExt::ToVector2(GetVelocity()).ToDirectionAndLength(
		HorizontalVelocityNormalized,
		HorizontalSpeed);

	UE_LOG(
		LogTemp,
		Log,
		TEXT("[%s] %s  %s"),
		*GetRequiredRotationDelta().ToCompactString(),
		*GetCameraGimbleRotation().ToCompactString(),
		*GetActorRotation().ToCompactString());
}

void APlayerCharacter::SetupPlayerInputComponent(
	UInputComponent* PlayerInputComponent)
{
	const APlayerController* PlayerController = Cast<APlayerController>(
		GetController());

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<
		UEnhancedInputLocalPlayerSubsystem>(
		PlayerController->GetLocalPlayer());

	Subsystem->ClearAllMappings();
	Subsystem->AddMappingContext(InputMapping, 0);

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(
		PlayerInputComponent);
	Input->BindAction(
		IA_Move,
		ETriggerEvent::Triggered,
		this,
		&APlayerCharacter::PlayerMove);
	Input->BindAction(
		IA_Jump,
		ETriggerEvent::Triggered,
		this,
		&APlayerCharacter::PlayerJump);
	Input->BindAction(
		IA_Look,
		ETriggerEvent::Triggered,
		this,
		&APlayerCharacter::PlayerLook);
	Input->BindAction(
		IA_Dash,
		ETriggerEvent::Triggered,
		this,
		&APlayerCharacter::PlayerDash);
	Input->BindAction(
		IA_Slide,
		ETriggerEvent::Triggered,
		this,
		&APlayerCharacter::PlayerSlide);
	Input->BindAction(
		IA_AttackPrimary,
		ETriggerEvent::Triggered,
		this,
		&APlayerCharacter::PlayerAttackPrimary);
	Input->BindAction(
		IA_AttackSecondary,
		ETriggerEvent::Triggered,
		this,
		&APlayerCharacter::PlayerAttackPrimary);

	// Once skill tree is implemented, overwrite the following line to bind control to the menu.
	// Input->BindAction(IA_Menu_SkillTree, ETriggerEvent::Triggered, SkillTree, &SkillTree::MenuOpenSkillTree);

	UE_LOG(LogInit, Verbose, TEXT("PlayerCharacter input initialized"));
}
