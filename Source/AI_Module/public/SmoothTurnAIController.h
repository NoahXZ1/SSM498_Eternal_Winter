// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DetourCrowdAIController.h"
#include "EGameTeam.h"
#include "SmoothTurnAIController.generated.h"

UCLASS()
class AI_MODULE_API ASmoothTurnAIController : public ADetourCrowdAIController
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EGameTeam TeamID;

protected:
    FRotator SmoothTargetRotation;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float SmoothFocusInterpSpeed = 30.0f;

    UPROPERTY()
    ACharacter* ControlledCharacter;
public:
    //virtual void BeginPlay() override;

    //virtual void Tick(float deltaTime) override;

    virtual void UpdateControlRotation(float DeltaTime, bool bUpdatePawn) override;

    virtual void SetGenericTeamId(const FGenericTeamId& InTeamID) override;
    virtual FGenericTeamId GetGenericTeamId() const override;

    void MoveToWithRootMotion(const FVector& Destination);

};