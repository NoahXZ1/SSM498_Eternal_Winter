// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "DynamicComposingCameraManager.generated.h"

class ACameraMainTarget;
/**
 * Camera manager that automatically frames several visible targets, keeping them in the viewport of the camera.
 */
UCLASS()
class SSMUNREAL_API ADynamicComposingCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()

public:
	ADynamicComposingCameraManager();

private:
#pragma region Methods

public:
	virtual void BeginPlay() override;

	virtual void UpdateCamera(const float DeltaTime) override;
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
