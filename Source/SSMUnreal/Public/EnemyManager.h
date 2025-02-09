// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SmoothTurnAIController.generated.h"
#include "Components/ActorComponent.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/EnvQueryInstanceBlueprintWrapper.h"
#include "EnemyManager.generated.h"

class UEnemyManager;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SSMUNREAL_API UEnemyManager : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UEnemyManager();

	// Custom destructor to cleanup instance variable
	~UEnemyManager();

	// The instance of the AIManager
	static UEnemyManager* instance;

	// Max power allowed to attack the player;
	UPROPERTY(EditAnywhere)
	int maxPower;

	// The location to send the enemy to
	FVector location;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	// current power attacking the player
	int curPower;

	int waiting = 0;

	UPROPERTY(EditAnywhere)
	UEnvQuery* AggroQuery;
	FEnvQueryRequest AggroQueryRequest;

public:
	// Getter for the instance
	static UEnemyManager* GetInstance() { return instance; };
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// location Getter
	UFUNCTION(BlueprintPure)
	FVector GetLocation() const { return location; };

	void RunAggroEQSQuery();

	void OnAggroQueryFinished(TSharedPtr<FEnvQueryResult> Result);

	// Returns if the enemy can be aggro
	UFUNCTION(BlueprintCallable)
	bool AddEnemy(int pwr);

	UFUNCTION(BlueprintCallable)
	void RemoveEnemy(int pwr);

};

UCLASS()
class SSMUNREAL_API UEnemyHelperLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	UFUNCTION(BlueprintPure, Category = "Enemy Helper Library")
	static inline UEnemyManager* GetEnemyManagerInstance()
	{
		return UEnemyManager::GetInstance();
	}
};