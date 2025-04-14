// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_RootMoveTo.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "DynamicRootMotion.h"


UBTTask_RootMoveTo::UBTTask_RootMoveTo()
{
    NodeName = FString("Move To (Root Motion)");
}

EBTNodeResult::Type UBTTask_RootMoveTo::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!AIController) return EBTNodeResult::Failed;

    ACharacter* AICharacter = Cast<ACharacter>(AIController->GetPawn());
    if (!AICharacter) return EBTNodeResult::Failed;

    AActor* TargetActor = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(TargetKey.SelectedKeyName));
    FVector TargetLocation;
    if (TargetActor)
    {
        TargetLocation = TargetActor->GetActorLocation(); // Move to Actor
    }
    else
    {
        TargetLocation = OwnerComp.GetBlackboardComponent()->GetValueAsVector(TargetKey.SelectedKeyName); // Move to Location
    }

    // Calculate direction to target
    FVector MovementDirection = (TargetLocation - AICharacter->GetActorLocation()).GetSafeNormal();

    // Push local movement direction to Animation Blueprint
    UDynamicRootMotion* AnimInstance = Cast<UDynamicRootMotion>(AICharacter->GetMesh()->GetAnimInstance());
    if (AnimInstance)
    {
        FVector LocalDirection = AICharacter->GetActorRotation().UnrotateVector(MovementDirection);
        if (LocalDirection.X)
            int x = 0;
        if (LocalDirection.Y)
            int y = 0;
        AnimInstance->LocalXDirection = LocalDirection.X;
        AnimInstance->LocalYDirection = LocalDirection.Y;
    }

    // Set a timer for move completion check
    FTimerHandle MoveCheckTimer;
    AICharacter->GetWorld()->GetTimerManager().SetTimer(MoveCheckTimer, FTimerDelegate::CreateLambda([this, AIController, TargetLocation]() {
        OnMoveCompleted(AIController->GetPawn()->GetActorLocation().Equals(TargetLocation, 50.0f), AIController);
        }), 0.5f, true);

    return EBTNodeResult::InProgress;
}

void UBTTask_RootMoveTo::OnMoveCompleted(bool bSuccess, AAIController* AIController)
{
    if (bSuccess)
    {
        FinishLatentTask(*Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()), EBTNodeResult::Succeeded);
    }
    else
    {
        FinishLatentTask(*Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()), EBTNodeResult::Failed);

    }
}