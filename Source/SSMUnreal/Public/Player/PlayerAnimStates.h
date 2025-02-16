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

UENUM(BlueprintType)
enum class EAttackState: uint8
{
	NoWeapon,
	DrawSword,
	SheathSword
};
