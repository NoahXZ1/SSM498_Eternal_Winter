// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Character.h"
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

	/**
	 * @brief Maximum speed of user-controlled movement.
	 */
	UPROPERTY(EditAnywhere, Category = "Input")
	float MovementSpeed;

	/**
	 * @brief The player camera.
	 */
	UPROPERTY(EditAnywhere)
	UCameraComponent* Camera;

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Jump;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Look;
#pragma endregion
};
