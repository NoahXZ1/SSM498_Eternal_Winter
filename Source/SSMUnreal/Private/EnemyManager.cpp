// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemyManager.h"
#include "IEnemyManagerAPI.h"

// Static reference to manager instance
UEnemyManager* UEnemyManager::instance = nullptr;

// Sets default values for this component's properties
UEnemyManager::UEnemyManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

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

	AggroQueryRequest = FEnvQueryRequest(AggroQuery, this->GetOwner());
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
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Getting Enemy"));
	AggroQueryRequest.Execute(EEnvQueryRunMode::SingleResult, this, &UEnemyManager::OnAggroQueryFinished);
}

void UEnemyManager::OnAggroQueryFinished(TSharedPtr<FEnvQueryResult> Result)
{
	if (Result->IsSuccessful())
	{
		AActor* bestEnemy = Result->GetItemAsActor(0);
		IIEnemyManagerAPI::Execute_SetAggro(bestEnemy);
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Selected Enemy"));
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("PROBLEM"));
	}
}

bool UEnemyManager::AddEnemy(int pwr, bool wasPassive)
{
	if (!inCombat)
	{
		inCombat = true;
		BeginCombat();
	}
	FString text = FString::FromInt(curPower);
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, text);
	if (curPower + pwr <= maxPower)
	{
		if (wasPassive)
			waiting--;
		curPower += pwr;
		return true;
	}
	else
	{
		if(!wasPassive)
			waiting++;
		return false;
	}
}


void UEnemyManager::RemoveEnemy(int pwr, bool death)
{
	FString text = FString::FromInt(curPower);
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, text);
	curPower -= pwr;
	if (curPower == 0 && waiting == 0 && death)
	{
		inCombat = false;
		StartEndCombatPeriod();
	}
}

bool UEnemyManager::ReserveAttackToken(int pwr)
{
	FString text = FString::FromInt(attackTokens);
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, text);
	if (attackTokens >= pwr)
	{
		attackTokens -= pwr;
		return true;
	};

	return false;
}

void UEnemyManager::ReturnAttackToken(int pwr)
{
	FString text = FString::FromInt(attackTokens);
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, text);
	attackTokens += pwr;
}

void UEnemyManager::BeginCombat()
{
	OnCombatBegin.Broadcast();
}

void UEnemyManager::StartEndCombatPeriod()
{
	// Clear the existing timer to reset the delay
	GetWorld()->GetTimerManager().ClearTimer(CombatEndTimerHandle);

	// Set a new timer to execute after 0.5 seconds
	GetWorld()->GetTimerManager().SetTimer(CombatEndTimerHandle, this, &UEnemyManager::TryEndCombat, 2.0f, false);
}

void UEnemyManager::TryEndCombat()
{
	if (!inCombat)
		OnCombatEnd.Broadcast();
}
