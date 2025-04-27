// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthSystem.h"

// Sets default values for this component's properties
UHealthSystem::UHealthSystem()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthSystem::BeginPlay()
{
	Super::BeginPlay();

	if (curHealth == 0.0f)
		UE_LOG(
			LogInit,
			Warning,
			TEXT("'%s' health is set as zero"),
			*GetOwner()->GetName())
}


// Called every frame
void UHealthSystem::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthSystem::TakeDamage(float dmg)
{
	if (dmg >= curHealth)
	{
		TriggerDeath();
		curHealth = 0;
	}
	else
		curHealth -= dmg;
}

void UHealthSystem::TriggerDeath()
{
	// Trigger the event
	OnDeath.Broadcast();
}

float UHealthSystem::ResetHealth()
{
	curHealth = maxHealth;
	return curHealth;
}

void UHealthSystem::ForceKill()
{
	TriggerDeath();
	curHealth = 0;
}

