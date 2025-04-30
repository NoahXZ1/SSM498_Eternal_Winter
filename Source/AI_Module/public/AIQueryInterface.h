// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "AIQueryInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UAIQueryInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class AI_MODULE_API IAIQueryInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent)
	bool GetStunned();

	UFUNCTION(BlueprintNativeEvent)
	bool GetEngaged();

	UFUNCTION(BlueprintNativeEvent)
	bool GetAlive();
};
