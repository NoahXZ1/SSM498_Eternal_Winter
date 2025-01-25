// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "SkillTree/SkillType.h"
#include "PlayerCharacter.generated.h"

/**
 * @brief Main player character.
 */
UCLASS()
class SSMUNREAL_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

#pragma region Methods

public:
	/**
	 * @brief Sets default values for this character's properties.
	 */
	APlayerCharacter();

	/**
	 * @brief Attempts to obtain the primary PlayerCharacter in the game world.
	 * @param World The world in which to retrieve the player from.
	 * @return The primary player, if found. Otherwise, nullptr.
	 */
	static APlayerCharacter* GetPrimaryPlayerCharacter(const UWorld* World);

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

	bool CanDash() const
	{
		return (DashTime <= 0 || DashCooldown < 0) && bDashAbilityEnabled;
	}

public:
	/**
	 * @brief Called every frame.
	 *
	 * @param DeltaTime Time between updates.
	 */
	virtual void Tick(float DeltaTime) override;

	/**
	 * @brief Called to bind functionality to input.
	 *
	 * @param PlayerInputComponent The player input data.
	 */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

#pragma endregion Methods

#pragma region Variables

protected:
	/**
	 * @brief Movement direction.
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "Input")
	FVector MovementDirection;

	UPROPERTY(VisibleInstanceOnly, Category = "Input")
	FVector LookInput;

	/**
	 * @brief Maximum speed of user-controlled movement.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float MovementSpeed = 1000;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float DashImpulse = 25;

	/**
	 * @brief How long to wait between dashes? If negative, no limit.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float DashCooldown = 5;

	/**
	 * @brief How long till the player can dash again?
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "Input")
	float DashTime = 0;

	/**
	 * @brief The player camera.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Camera")
	UCameraComponent* Camera;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArm;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FVector CameraTarget = FVector(0, 0, 1);

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float MaxCameraPitch = 60;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float MinCameraPitch = -60;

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
	 * @brief The input action to bring up the skill tree menu.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Menu_SkillTree;

#pragma region Skill Flags
	/**
	 * @brief Whether the dash skill has been unlocked.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill Flags")
	bool bDashAbilityEnabled = false;
#pragma endregion 
#pragma endregion
};
