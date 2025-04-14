// Fill out your copyright notice in the Description page of Project Settings.


#include "AI_Module/public/SmoothTurnAIController.h"
#include "NavigationSystem.h"
#include "NavMesh/NavMeshPath.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

void ASmoothTurnAIController::UpdateControlRotation(float DeltaTime, bool bUpdatePawn)
{
    //Call the original method without updating the pawn
    Super::UpdateControlRotation(DeltaTime, false);

    //Smooth and change the pawn rotation
    if (bUpdatePawn)
    {
        //Get pawn
        APawn* const MyPawn = GetPawn();
        //Get Pawn current rotation
        const FRotator CurrentPawnRotation = MyPawn->GetActorRotation();

        //Calculate smoothed rotation
        SmoothTargetRotation = UKismetMathLibrary::RInterpTo_Constant(MyPawn->GetActorRotation(), ControlRotation, DeltaTime, SmoothFocusInterpSpeed);
        //Check if we need to change
        if (CurrentPawnRotation.Equals(SmoothTargetRotation, 1e-3f) == false)
        {
            //Change rotation using the Smooth Target Rotation
            MyPawn->FaceRotation(SmoothTargetRotation, DeltaTime);
        }
    }
}

void ASmoothTurnAIController::SetGenericTeamId(const FGenericTeamId& InTeamID)
{
    TeamID = (EGameTeam)InTeamID.GetId();
}

FGenericTeamId ASmoothTurnAIController::GetGenericTeamId() const
{
    return uint8(TeamID);
}

void ASmoothTurnAIController::MoveToWithRootMotion(const FVector& Destination)
{
    /*
    if (!ControlledCharacter) return;

    UWorld world = UWorld();
    // Find path manually
    UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent(world);
    if (!NavSys) return;

    FNavPathSharedPtr Path = NavSys->FindPathToLocationSynchronously(GetWorld(), ControlledCharacter->GetActorLocation(), Destination);
    if (Path.IsValid() && Path->GetPathPoints().Num() > 0)
    {
        //TargetPathPoints = Path->GetPathPoints();
    }
    */
}
