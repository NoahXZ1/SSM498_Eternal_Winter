// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/CameraOrbitalTarget.h"

FVector ACameraOrbitalTarget::SetTheta(const FQuat& Rotation)
{
	const FVector NewLocation = Rotation.GetForwardVector() * OrbitRadius + OrbitCenter;
	SetActorLocationAndRotation(NewLocation, Rotation);
	return NewLocation;
}

FVector ACameraOrbitalTarget::SetTheta(const FRotator& Rotation)
{
	return SetTheta(Rotation.Quaternion());
}

FVector ACameraOrbitalTarget::SetTheta(const FVector& Forwards)
{
	const FVector NewLocation = Forwards * OrbitRadius + OrbitCenter;
	SetActorLocationAndRotation(NewLocation, Forwards.Rotation());
	return NewLocation;
}

FVector ACameraOrbitalTarget::SetOrbit(const FVector& Center,
                                       const FVector& Target)
{
	SetCenter(Center);
	return SetOrbit(Target);
}

FVector ACameraOrbitalTarget::SetOrbit(const FVector& Target)
{
	const FVector NewLocation = (Target - OrbitCenter).GetSafeNormal() *
		OrbitRadius + OrbitCenter;
	SetActorLocation(NewLocation);
	return NewLocation;
}
