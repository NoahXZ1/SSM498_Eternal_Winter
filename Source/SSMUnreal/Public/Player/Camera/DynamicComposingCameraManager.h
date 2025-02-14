// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "DynamicComposingCameraManager.generated.h"

class ACameraMainTarget;
/**
 * @brief Camera manager that automatically frames several visible targets,
 * keeping them in the viewport of the camera.
 */
UCLASS()
class SSMUNREAL_API ADynamicComposingCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()

public:
	/**
	 * @brief Sets default values for this actor's properties.
	 */
	ADynamicComposingCameraManager();

private:
#pragma region Methods

public:
	/**
	 * @brief Called when the game starts or when spawned.
	 */
	virtual void BeginPlay() override;
#pragma endregion

#pragma region Variables
#pragma region Memebers

protected:
	/**
	 * @brief The thing to look at.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera Target")
	ACameraMainTarget* TargetMain;
#pragma endregion
#pragma endregion
};
