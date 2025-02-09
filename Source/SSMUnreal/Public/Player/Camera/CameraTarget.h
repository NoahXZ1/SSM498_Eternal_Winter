// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraTarget.generated.h"

DECLARE_LOG_CATEGORY_CLASS(LogCameraTargeting, Log, All);

/**
 * A camera target interface for the DynamicComposingCameraManager (and perhaps other camera managers as well).
 */
UCLASS(Abstract)
class SSMUNREAL_API ACameraTarget : public AActor
{
	GENERATED_BODY()

#pragma region Methods
protected:
	virtual void BeginPlay() override;
#pragma endregion
	
#pragma region Variables
protected:
	/**
	 * The camera manager that will be following this target.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	APlayerCameraManager* CameraManager;
#pragma endregion
};
