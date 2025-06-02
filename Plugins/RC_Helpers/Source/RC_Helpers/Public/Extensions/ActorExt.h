#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

DECLARE_LOG_CATEGORY_CLASS(LogRCActorExt, Log, All);

namespace ActorExt
{
	/**
	 * @brief Spawns in an actor. This is a shortcut to the existing method located in World.h
	 * @tparam T Actor type.
	 * @param Owner Owner to assign to the new actor.
	 * @param Name Name specified.
	 * @param Location Location to place the actor.
	 * @param Rotation Rotation the actor should have when spawned.
	 * @return The spawned actor.
	 */
	template <class T>
	T* SpawnActor(
		AActor* Owner,
		const FName Name,
		const FVector& Location,
		const FRotator& Rotation)
	{
		FActorSpawnParameters SpawnParams = FActorSpawnParameters();
		SpawnParams.Owner = Owner;
		SpawnParams.Name = MakeUniqueObjectName(
			Owner->GetWorld(),
			T::StaticClass(),
			Name);

		T* Spawned = Owner->GetWorld()->SpawnActor<T>(
			Location,
			Rotation,
			SpawnParams);
		Spawned->AddComponentByClass(
			USceneComponent::StaticClass(),
			false,
			Owner->GetActorTransform(),
			false);
		return Spawned;
	}

	/**
	 * @brief Spawns in an actor. This is a shortcut to the existing method located in World.h
	 * @tparam T Actor type.
	 * @param Owner Owner to assign to the new actor.
	 * @param Name Name specified.
	 * @param Transform The transform the new actor should inherit.
	 * @return The spawned actor.
	 */
	template <class T>
	T* SpawnActor(AActor* Owner, const FName Name, const FTransform& Transform)
	{
		return SpawnActor<T>(
			Owner,
			Name,
			Transform.GetLocation(),
			Transform.Rotator());
	}

	/**
	 * @brief Spawns in an actor at Owner. This is a shortcut to the existing
	 * method located in World.h.
	 * @tparam T Actor type.
	 * @param Owner Owner to assign to the new actor.
	 * @param Name Name specified.
	 * @return The spawned actor.
	 */
	template <class T>
	T* SpawnActor(AActor* Owner, const FName Name)
	{
		return SpawnActor<T>(Owner, Name, Owner->GetActorTransform());
	}

	/**
	 * @brief Conditionally spawns an instance of Actor if it is null.
	 * @tparam T Actor type.
	 * @param Owner Owen to assign to the new actor.
	 * @param Actor The new or existent actor.
	 * @param Name Name of the new actor. Ignored if actor is already valid.
	 * @return True if actor had already been spawned, false otherwise.
	 */
	template <class T>
	bool SpawnActorIfNull(AActor* Owner, T*& Actor, const FName Name)
	{
		if (Actor)
		{
			return true;
		}

		Actor = SpawnActor<T>(Owner, Name, Owner->GetActorTransform());
		return false;
	}
}
