// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SmoothTurnAIController.generated.h"
#include "Components/ActorComponent.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/EnvQueryInstanceBlueprintWrapper.h"
#include "Delegates/Delegate.h"
#include "EnemyManager.generated.h"

class UEnemyManager;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCombatBegin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCombatEnd);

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

	// Max power allowed to be aggressive towards the player;
	UPROPERTY(EditAnywhere)
	int maxPower;

	// The location to send the enemy to
	FVector location;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnCombatBegin OnCombatBegin;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnCombatEnd OnCombatEnd;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int attackTokens;

	// current power attacking the player
	UPROPERTY(BlueprintReadOnly)
	int32 curPower;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	int waiting = 0;

	bool inCombat;

	FTimerHandle CombatEndTimerHandle;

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
	bool AddEnemy(int pwr, bool wasPassive = false);

	UFUNCTION(BlueprintCallable)
	void RemoveEnemy(int pwr, bool death = false);

	// Returns if the enemy can attack the player
	UFUNCTION(BlueprintCallable)
	bool ReserveAttackToken(int pwr);

	// Returns if the enemy can attack the player
	UFUNCTION(BlueprintCallable)
	void ReturnAttackToken(int pwr);

	UFUNCTION(BlueprintPure)
	int32 GetCurPower() const { return curPower; }

	UFUNCTION(BlueprintPure)
	int GetAttackTokens() const { return attackTokens; }

	// Trigger beginning of combat
	void BeginCombat();

	// Trigger end of combat event
	void TryEndCombat();

	void StartEndCombatPeriod();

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