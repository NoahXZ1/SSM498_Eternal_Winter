// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SmoothTurnAIController.generated.h"
#include "Components/ActorComponent.h"
#include "EnemyManager.generated.h"

class UEnemyManager;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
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
	UPROPERTY(EditInstanceOnly)
	int power;

	// The location to send the enemy to
	FVector location;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	std::vector<std::shared_ptr<ASmoothTurnAIController>> enemies;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// location Getter
	UFUNCTION(BlueprintPure)
	FVector GetLocation() const { return location; };

	UFUNCTION(BlueprintCallable)
	void Test() {};

		
};
