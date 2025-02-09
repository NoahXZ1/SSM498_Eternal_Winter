// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "FTeamAttitude.h" 
#include "GenericTeamAgentInterface.h"
#include "SSMTeamSettings.generated.h"

/**
 * 
 */
UCLASS(Config = Game, DefaultConfig)
class AI_MODULE_API USSMTeamSettings : public UDeveloperSettings
{
	GENERATED_BODY()
public:
    UPROPERTY(Category = "AI", EditAnywhere, BlueprintReadOnly, Config)
    TArray<FTeamAttitude> TeamAttitudes;
public:

    USSMTeamSettings(const FObjectInitializer& ObjectInitializer);

    static const USSMTeamSettings* Get();

    UFUNCTION(Category = "AI", BlueprintPure)
    static ETeamAttitude::Type GetAttitude(FGenericTeamId Of, FGenericTeamId Towards);
};
