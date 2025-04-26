// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputSubsystems.h"
#include "GenericTeamAgentInterface.h"
#include "Components/InputComponent.h"
#include "GameFramework/Character.h"
#include "Player/PlayerAnimStates.h"
#include "SkillTree/SkillType.h"
#include "PlayerCharacter.generated.h"

/**
 * @brief Main player character.
 */
UCLASS()
class SSMUNREAL_API APlayerCharacter : public ACharacter,
                                       public IGenericTeamAgentInterface
{
	GENERATED_BODY()

#pragma region Methods
#pragma region Instantiation

public:
	/**
	 * @brief Sets default values for this character's properties.
	 */
	APlayerCharacter();

	/**
	 * @brief Called to bind functionality to input.
	 *
	 * @param PlayerInputComponent The player input data.
	 */
	virtual void SetupPlayerInputComponent(
		UInputComponent* PlayerInputComponent) override;

protected:
	/**
	 * @brief Called when the game starts or when spawned.
	 */
	virtual void BeginPlay() override;
#pragma endregion

public:
	/**
	 * @brief Accepts some skill from the skill tree. You can get the
	 * PlayerCharacter with the GetPrimaryPlayerCharacter command.
	 * @param Skill The SkillType being obtained by the player.
	 */
	void AcceptSkill(const ESkillType Skill);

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
	UFUNCTION(BlueprintPure, Category="Input", meta=(BlueprintThreadSafe))
	UPARAM(DisplayName="CanDash")
	bool CanDash() const
	{
		return (DashTime <= 0 || DashCooldown < 0) && bDashAbilityEnabled;
	}

	/**
	 * @return The percentage of the dash cooldown, usually ranging from 0 (when
	 * dash is ready) to one (when dash was just used. This is set to -1 if the
	 * dash ability is disabled, or it is set to 0 if the cooldown is
	 * non-positive.
	 */
	UFUNCTION(BlueprintPure, Category="Input", meta=(BlueprintThreadSafe))
	UPARAM(DisplayName="CooldownPercent")
	float DashCooldownPercent() const
	{
		if (DashCooldown <= 0)
			return 0;
		if (!bDashAbilityEnabled)
			return -1;
		return DashTime / DashCooldown;
	}

	/**
	 * @brief Handle player primary attack.
	 * @param Instance The movement instance.
	 */
	void PlayerAttackPrimary(const FInputActionInstance& Instance);

	/**
	 * @brief Handle player secondary attack.
	 * @param Instance The movement instance.
	 */
	void PlayerAttackSecondary(const FInputActionInstance& Instance);

	/**
	 * @brief Handle player spin attack.
	 * @param Instance The movement instance.
	 */
	void PlayerAttackSpin(const FInputActionInstance& Instance);

	/**
	 * @brief Handle player spin attack.
	 * @param Instance The movement instance.
	 */
	void PlayerApplyMagic(const FInputActionInstance& Instance);
#pragma endregion
	
#pragma region Update

public:
	/**
	 * @brief Called every frame.
	 *
	 * @param DeltaTime Time between updates.
	 */
	virtual void Tick(float DeltaTime) override;
#pragma endregion

#pragma region Getters / Setters

	/**
	 * @brief Gets the current movement input.
	 * @return The movement input.
	 */
	UFUNCTION(BlueprintGetter)
	[[nodiscard]] FVector GetMoveInput() const
	{
		return MoveInput;
	}

	/**
	 * @brief Gets the current look input.
	 * @return The look input.
	 */
	UFUNCTION(BlueprintGetter)
	[[nodiscard]] FVector GetLookInput() const
	{
		return LookInput;
	}

	/**
	 * @brief Gets the camera focus point, where the camera pointed at.
	 * @return The camera focus point.
	 */
	UFUNCTION(BlueprintGetter)
	[[nodiscard]] FVector GetLookAtPoint() const
	{
		return LookAtPoint;
	}

	/**
	 * @brief Gets the camera gimble rotation, which is the component rotation
	 * of the SpringArm.
	 * @return The camera gimble rotator.
	 */
	/*UFUNCTION(BlueprintGetter)
	[[nodiscard]] FRotator GetCameraGimbleRotation() const
	{
		return SpringArm->GetComponentRotation();
	}*/

	/**
	 * @brief Sets the camera focus point, where the camera pointed at.
	 * @param Target The new look at target.
	 */
	UFUNCTION(BlueprintSetter)
	void SetLookAtPoint(const FVector& Target)
	{
		this->LookAtPoint = Target;
	}

	// /**
	//  * @brief Sets the camera gimble rotation, which is the component rotation
	//  * of the SpringArm.
	//  * @param WorldRotation The new rotation for the SpringArm.
	//  */
	/*UFUNCTION(BlueprintSetter)
	void SetCameraGimbleRotation(const FRotator& WorldRotation) const
	{
		SpringArm->SetWorldRotation(FRotator(WorldRotation.Pitch, WorldRotation.Yaw, 0));
	}*/

	/**
	 * @brief Attempts to obtain the primary PlayerCharacter in the game world.
	 * @param World The world in which to retrieve the player from.
	 * @return The primary player, if found. Otherwise, nullptr.
	 */
	UFUNCTION(BlueprintCallable, Category="Player")
	static APlayerCharacter* GetPrimaryPlayerCharacter(const UWorld* World);

	/**
	 * @brief Attempts to obtain the primary PlayerCharacter in the game world.
	 * @param WorldObject The object that is used to obtain the world reference.
	 * @return The primary player, if found. Otherwise, nullptr.
	 */
	UFUNCTION(BlueprintCallable, Category="Player")
	static APlayerCharacter* GetPrimaryPlayerCharacterFromObject(const UObject* WorldObject)
	{
		return GetPrimaryPlayerCharacter(WorldObject->GetWorld());
	}

	/**
	 * @brief Tries to cast InPawn to APlayerCharacter.
	 * @param InPawn Pawn to cast from.
	 * @return A pointer to the player character if it can be cast from InPawn,
	 * otherwise nullptr.
	 */
	static APlayerCharacter* CastFromPawn(APawn* InPawn);

	virtual void SetGenericTeamId(const FGenericTeamId& InTeamID) override
	{
		TeamID = InTeamID;
	}

	virtual FGenericTeamId GetGenericTeamId() const override
	{
		return TeamID;
	}
#pragma endregion
#pragma endregion Methods

#pragma region Variables
#pragma region Members

protected:
	/**
	 * @TeamID
	 */
	UPROPERTY(Category = "Team", BlueprintReadWrite, EditAnywhere)
	uint8 TeamID;

	/**
	 * @brief Movement input.
	 */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Input")
	FVector MoveInput;

	/**
	 * @brief Camera pan input.
	 */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Input")
	FVector LookInput;

	/**
	 * @brief How long till the player can dash again?
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "Input")
	float DashTime = 0;

	/**
	 * @brief What should the player be looking at (in world space)?
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "Camera Movement")
	FVector LookAtPoint;

	/**
	 * @brief Normalized velocity without the Z component.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera Movement")
	FVector2D HorizontalVelocityNormalized;

	/**
	 * @brief Current speed (length of velocity) minus the Z component.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera Movement")
	double HorizontalSpeed;

	/**
	 * @brief The current animation state for movement.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Anim Flags")
	EMoveState MoveState;

	/**
	 * @brief The current animation state for attacking.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Anim Flags")
	EAttackState AttackState;
#pragma endregion

#pragma region Settings

protected:
	/**
	 * @brief The minimum speed at which the slide input performs a slide,
	 * rather than a crouch.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category = "Character Movement: Slide",
		meta=(Units="cm/s"))
	float MinSlideSpeed = 100;

	/**
	 * @brief The impulse given the player when starting to slide.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category="Character Movement: Slide",
		meta=(Units="cm/s"))
	float SlideImpulse = 5000;

	/**
	 * @brief Impulse given to the dash movement.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	float DashImpulse = 5000;

	/**
	 * @brief How long to wait between dashes? If negative, no limit.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float DashCooldown = 5;

	/**
	 * @brief Camera sensitivity for the Yaw and Pitch (x, y).
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FVector2D CameraSensitivity = FVector2D(0.1f, 0.1f);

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
	/*UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* Camera;*/

	/**
	 * @brief Spring arm controlling the camera.
	 */
	/*UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArm;*/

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
	 * @brief The input action for secondary attacks.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_AttackSecondary;

	/**
	 * @brief The input action for secondary attacks.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_AttackSpin;

	/**
	 * @brief The input action for secondary attacks.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Magic;

	/**
	 * @brief The input action to bring up the skill tree menu.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Menu_SkillTree;


#pragma endregion
#pragma endregion
};
