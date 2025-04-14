// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_RootMoveTo.generated.h"

/**
 * 
 */
UCLASS()
class SSMUNREAL_API UBTTask_RootMoveTo : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTTask_RootMoveTo();

protected:
	UPROPERTY(EditAnywhere, Category = "AI")
	FBlackboardKeySelector TargetKey;

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
	void OnMoveCompleted(bool bSuccess, AAIController* AIController);
	
};
