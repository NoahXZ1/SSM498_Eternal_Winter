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
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
		float LocalXDirection;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
		float LocalYDirection;
	public:
		// This will be called every frame to modify root motion rotation
		virtual void NativeUpdateAnimation(float DeltaSeconds) override;

		// Adjust root motion rotation
		UFUNCTION(BlueprintCallable, Category = "Root Motion")
		void RotateRoot(FRotator RotationInput);

		// Adjust root motion translation
		UFUNCTION(BlueprintCallable, Category = "Root Motion")
		void TranslateRoot(FVector MovementInput);

		// Helper function to apply root motion rotation
		void ApplyRootMotionRotation(const FRotator& RotationInput);

		// Helper function to apply root motion tranlslation
		void ApplyRootMotionTranslate(const FVector& MovementInput);
};
