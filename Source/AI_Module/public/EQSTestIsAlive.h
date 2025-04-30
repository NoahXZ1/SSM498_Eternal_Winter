// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnvironmentQuery/EnvQueryTest.h"
#include "EQSTestIsAlive.generated.h"

/**
 * 
 */
UCLASS()
class AI_MODULE_API UEQSTestIsAlive : public UEnvQueryTest
{
	GENERATED_BODY()

public:

	UEQSTestIsAlive();

	virtual void RunTest(FEnvQueryInstance& QueryInstance) const override;

	virtual FText GetDescriptionDetails() const override;
	
};
