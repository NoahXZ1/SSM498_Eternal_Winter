// Fill out your copyright notice in the Description page of Project Settings.

#include "AI_Module/public/AIQueryInterface.h"
#include "EnemyManager.h"

// Static reference to manager instance
UEnemyManager* UEnemyManager::instance = nullptr;

// Sets default values for this component's properties
UEnemyManager::UEnemyManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	AggroQueryRequest = FEnvQueryRequest(AggroQuery, this);

	// ...
}

UEnemyManager::~UEnemyManager()
{
	if (UEnemyManager::instance == this)
		UEnemyManager::instance = nullptr;
}


// Called when the game starts
void UEnemyManager::BeginPlay()
{
	Super::BeginPlay();
	if (!instance)
		instance = this;
	else
		this->DestroyComponent();
	// ...
	
}


// Called every frame
void UEnemyManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
void UEnemyManager::RunAggroEQSQuery()
{
	AggroQueryRequest.Execute(EEnvQueryRunMode::SingleResult, this, &UEnemyManager::OnAggroQueryFinished);
}

void UEnemyManager::OnAggroQueryFinished(TSharedPtr<FEnvQueryResult> Result)
{
	if (Result->IsSuccessful())
	{
		AActor* bestEnemy = Result->GetItemAsActor(0);
		IAIQueryInterface::Execute_SetAggro(bestEnemy);
	}
}

bool UEnemyManager::AddEnemy(int pwr)
{
	if (curPower < maxPower)
	{
		curPower += pwr;
		return true;
	}
	else
	{
		waiting++;
		return false;
	}
}


void UEnemyManager::RemoveEnemy(int pwr)
{
	curPower -= pwr;
	if (waiting)
	{
		RunAggroEQSQuery();
	}
}
