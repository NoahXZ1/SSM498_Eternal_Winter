// Fill out your copyright notice in the Description page of Project Settings.


#include "DynamicRootMotion.h"
#include "GameFramework/Actor.h"


void UDynamicRootMotion::NativeUpdateAnimation(float DeltaSeconds)
{
}

void UDynamicRootMotion::RotateRoot(FRotator RotationInput)
{
	ApplyRootMotionRotation(RotationInput);
}

void UDynamicRootMotion::TranslateRoot(FVector MovementInput)
{
    ApplyRootMotionTranslate(MovementInput);
}

void UDynamicRootMotion::ApplyRootMotionRotation(const FRotator& RotationInput)
{
    if (!TryGetPawnOwner()) return;

    // Get the current root motion transform
    FTransform RootMotionTransform = TryGetPawnOwner()->GetRootComponent()->GetRelativeTransform();

    // Adjust root motion rotation by the input amount
    FRotator CurrentRotation = RootMotionTransform.GetRotation().Rotator();
    FRotator AdjustedRotation = CurrentRotation + RotationInput;

    // Apply the updated rotation to the root motion transform
    RootMotionTransform.SetRotation(AdjustedRotation.Quaternion());
    TryGetPawnOwner()->GetRootComponent()->SetRelativeTransform(RootMotionTransform);
}

void UDynamicRootMotion::ApplyRootMotionTranslate(const FVector& MovementInput)
{
    if (!TryGetPawnOwner()) return;

    // Get the current root motion transform
    FTransform RootMotionTransform = TryGetPawnOwner()->GetRootComponent()->GetRelativeTransform();

    // Adjust root motion rotation by the input amount
    FVector CurrentLocation = RootMotionTransform.GetLocation();
    FVector AdjustedLocation = CurrentLocation + MovementInput;

    // Apply the updated rotation to the root motion transform
    RootMotionTransform.SetLocation(AdjustedLocation);
    TryGetPawnOwner()->GetRootComponent()->SetRelativeTransform(RootMotionTransform);
}
