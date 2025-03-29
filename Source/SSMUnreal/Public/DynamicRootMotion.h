// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "DynamicRootMotion.generated.h"

/**
 * 
 */
UCLASS()
class SSMUNREAL_API UDynamicRootMotion : public UAnimInstance
{
	GENERATED_BODY()

	public:
		// This will be called every frame to modify root motion rotation
		virtual void NativeUpdateAnimation(float DeltaSeconds) override;

		// Adjust Root motion rotation BP exposed
		UFUNCTION(BlueprintCallable, Category = "Root Motion")
		void RotateRoot(FRotator RotationInput);

		// Helper function to apply root motion adjustments
		void ApplyRootMotionRotation(const FRotator& RotationInput);
};
