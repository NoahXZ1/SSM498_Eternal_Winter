// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "SkillTree/SkillType.h"
#include "PlayerCharacter.generated.h"

DECLARE_DELEGATE_OneParam(FInputUpdated, const FVector&);

/**
 * @brief Main player character.
 */
UCLASS()
class SSMUNREAL_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

#pragma region Methods

public:
#pragma region Instantiation
	/**
	 * @brief Sets default values for this character's properties.
	 */
	APlayerCharacter();

	/**
	 * @brief Called to bind functionality to input.
	 *
	 * @param PlayerInputComponent The player input data.
	 */
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
#pragma endregion

	/**
	 * @brief Accepts some skill from the skill tree. You can get the PlayerCharacter with the GetPrimaryPlayerCharacter
	 * command.
	 * @param Skill The SkillType being obtained by the player.
	 */
	void AcceptSkill(const ESkillType Skill);

protected:
	/**
	 * @brief Called when the game starts or when spawned.
	 */
	virtual void BeginPlay() override;

#pragma region Input Handlers
	/**
	 * @brief Handle player movement axis.
	 * @param Instance The movement instance.
	 */
	void PlayerMove(const FInputActionInstance& Instance);

	/**
	 * @brief Handle player jumping.
	 * @param Instance The movement instance.
	 */
	void PlayerJump(const FInputActionInstance& Instance);

	/**
	 * @brief Handle player looking.
	 * @param Instance The movement instance.
	 */
	void PlayerLook(const FInputActionInstance& Instance);

	/**
	 * @brief Handle player dash.
	 * @param Instance The movement instance.
	 */
	void PlayerDash(const FInputActionInstance& Instance);

	/**
	 * @brief Handle player slides.
	 * @param Instance The movement instance.
	 */
	void PlayerSlide(const FInputActionInstance& Instance);

	/**
	 * @return Whether the player can perform a dash at any given moment.
	 */
	bool CanDash() const
	{
		return (DashTime <= 0 || DashCooldown < 0) && bDashAbilityEnabled;
	}

	/**
	 * @brief Handle player primary attack.
	 * @param Instance The movement instance.
	 */
	void PlayerAttackPrimary(const FInputActionInstance& Instance);
#pragma endregion

public:
	/**
	 * @brief Called every frame.
	 *
	 * @param DeltaTime Time between updates.
	 */
	virtual void Tick(float DeltaTime) override;

#pragma region Getters

	[[nodiscard]] FVector GetMoveInput() const
	{
		return MoveInput;
	}

	[[nodiscard]] FVector GetLookInput() const
	{
		return LookInput;
	}

	/**
	 * @brief Attempts to obtain the primary PlayerCharacter in the game world.
	 * @param World The world in which to retrieve the player from.
	 * @return The primary player, if found. Otherwise, nullptr.
	 */
	static APlayerCharacter* GetPrimaryPlayerCharacter(const UWorld* World);
#pragma endregion
#pragma endregion Methods

#pragma region Variables
#pragma region Member Variables

public:
	/**
	 * @brief Called when the player's move input is updated. Allows for other scripts to use this data.
	 * @note The input will NOT have been processed yet by the physics at this point.
	 */
	FInputUpdated MoveInputUpdated;

	/**
	 * @brief Called when the player's look input is updated. Allows for other scripts to use this data.
	 */
	FInputUpdated LookInputUpdated;

protected:
	/**
	 * @brief Movement input.
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "Input")
	FVector MoveInput;

	/**
	 * @brief Camera pan input.
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "Input")
	FVector LookInput;

	/**
	 * @brief How long till the player can dash again?
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "Input")
	float DashTime = 0;
#pragma endregion

#pragma region Settings
	/**
	 * @brief Maximum sprint speed.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Movement: Walking", meta=(Units="cm/s"))
	float MaxSprintSpeed = 900;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Movement: Walking", meta=(Units="cm/s"))
	float MaxSlideSpeed = 1800;

	/**
	 * @brief Impulse given to the dash movement.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float DashImpulse = 25;

	/**
	 * @brief How long to wait between dashes? If negative, no limit.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float DashCooldown = 5;

	/**
	 * @brief Maximum pitch of the camera, in degrees.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float MaxCameraPitch = 60;

	/**
	 * @brief Minimum pitch of the camera, in degrees.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float MinCameraPitch = -60;

	/**
	 * @brief Camera sensitivity for the Yaw and Pitch (x, y).
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FVector2D CameraSensitivity = FVector2D(0.1f, 0.1f);

	/**
	 * @brief Ending position where the camera arm ends (where the camera is attached to).
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FVector CameraArmLocation = FVector(0.0f, 0.0f, 50.0f);

	/**
	 * @brief Rotation of the camera arm.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FRotator CameraArmRotation = FRotator(-60.0f, 0.0f, 0.0f);

#pragma region Skill Flags
	/**
	 * @brief Whether the dash skill has been unlocked.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill Flags")
	bool bDashAbilityEnabled = false;
#pragma endregion
#pragma endregion

#pragma region References
	/**
	 * @brief The player camera.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Camera")
	UCameraComponent* Camera;

	/**
	 * @brief Spring arm controlling the camera.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArm;

	/**
	 * @brief MappingContext for player input.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* InputMapping;

	/**
	 * @brief The input action for movement.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Move;

	/**
	 * @brief The input action for jumping.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Jump;

	/**
	 * @brief The input action for looking around.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Look;

	/**
	 * @brief The input action for dashing.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Dash;

	/**
	 * @brief The input action for sliding.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Slide;

	/**
	 * @brief The input action for primary attacks.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_AttackPrimary;

	/**
	 * @brief The input action to bring up the skill tree menu.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Menu_SkillTree;


#pragma endregion
#pragma endregion
};
