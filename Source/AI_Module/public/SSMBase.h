// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SSMBase.generated.h"

/**
 * 
 */
UCLASS()
class AI_MODULE_API ASSMBase : public AGameModeBase
{
	GENERATED_BODY()
	public:
		void StartPlay() override;
};
