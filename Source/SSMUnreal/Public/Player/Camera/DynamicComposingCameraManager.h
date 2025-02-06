// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "DynamicComposingCameraManager.generated.h"

class ADynamicComposingTarget;
/**
 * Camera manager that automatically frames several visible targets, keeping them in the viewport of the camera.
 */
UCLASS()
class SSMUNREAL_API ADynamicComposingCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()

#pragma region Variables
#pragma region Settings
public:
	/**
	 * The arc in front of the player in which targets are detected.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Auto Target", meta=(Units="rad"))
	float AutotargetHalfArc = 0.523598775598;	// < pi / 6 = 30 degrees 

	/**
	 * The distance from the player in which targets can be detected.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Auto Target", meta=(Units="cm"))
	float AutotargetDistance = 25000;
#pragma endregion

#pragma region Memebers
protected:
	/**
	 * The thing to look at.
	 */
	TSharedPtr<ADynamicComposingTarget> LookAt;
#pragma endregion
#pragma endregion
	
#pragma region Methods
public:
	virtual void BeginPlay() override;
	
	virtual void UpdateCamera(float DeltaTime) override;

protected:
	/**
	 * Retrieves all actors we can target.
	 * @return All targetable actors.
	 */
	void GetTargetable(TArray<AActor*>& Out) const;
#pragma endregion
};
