#pragma once

#include "CoreMinimal.h"

/**
 * @brief Move state of the player. Only one state is valid at a time.
 * @deprecated THIS IS CURRENTLY NOT IN USE, but I'm keeping this here in case
 * it's needed in the future.
 */
UENUM(BlueprintType)
enum class EMoveState: uint8
{
	Idle,
	Walk,
	Jump,
	Dash,
	Crawl
};

/**
 * @brief Attack state of the player. The player can make one or two attack
 * "groups".
 */
UENUM(
	BlueprintType,
	meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EAttackState: uint8
{
	NoWeapon = 0,
	Primary = 1 << 0,
	Secondary = 1 << 1,
};

ENUM_CLASS_FLAGS(EAttackState)
