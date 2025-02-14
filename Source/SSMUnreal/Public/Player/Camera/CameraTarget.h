// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraTarget.generated.h"

class APlayerCharacter;
DECLARE_LOG_CATEGORY_CLASS(LogCameraTargeting, Log, All);

/**
 * @brief A camera target interface for the DynamicComposingCameraManager
 * (and perhaps other camera managers as well).
 */
UCLASS(Abstract)
class SSMUNREAL_API ACameraTarget : public AActor
{
	GENERATED_BODY()

#pragma region Methods
protected:
	/**
	 * @brief Called when actor is instantiated or when game starts.
	 */
	virtual void BeginPlay() override;
#pragma endregion
	
#pragma region Variables
protected:
	/**
	 * @brief The camera manager that will be following this target.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	APlayerCameraManager* CameraManager;

	/**
	 * @brief The player character associated with the CameraManager.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	APlayerCharacter* PlayerCharacter;
#pragma endregion
};
