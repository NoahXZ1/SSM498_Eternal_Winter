#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EMoveState: uint8
{
	Idle,
	Walk,
	Jump,
	Dash,
	Crawl
};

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
