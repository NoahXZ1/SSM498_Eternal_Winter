// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/Camera/CameraOrbitalTarget.h"

#include "Extensions/ShortcutsExt.h"

void ACameraOrbitalTarget::Tick(const float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	OrbitRotation = GetActorRotation();
}

FVector ACameraOrbitalTarget::SetOrbitParameters(
	const FVector& Center,
	const double& Radius,
	const FRotator& Rotation)
{
	this->OrbitCenter = Center;
	this->OrbitRadius = Radius;

	const FVector Forwards = Rotation.Quaternion().GetForwardVector();
	const FVector NewLocation = Forwards * Radius + Center;
	SetActorLocationAndRotation(NewLocation, Rotation);

	return NewLocation;
}

void ACameraOrbitalTarget::DrawOrbit(
	const double& DeltaTime,
	const FColor& Color,
	const double& Depth,
	const double& Size) const
{
	const FVector Euler = OrbitRotation.Euler();
	DrawCircle(
		GetWorld(),
		OrbitCenter,
		Euler.XAxisVector,
		Euler.YAxisVector,
		Color.WithAlpha(trunc(Color.A / 2.0)),
		OrbitRadius,
		64,
		false,
		DeltaTime,
		Depth,
		Size);
	ShortcutsExt::DrawDebugLocation(
		this,
		Color,
		DeltaTime,
		Size * 2,
		Depth + 1);
}
