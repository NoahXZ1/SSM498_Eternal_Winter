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

	// ...
	
}


// Called every frame
void UHealthSystem::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthSystem::TakeDamage(float dmg)
{
	if (!bIsInvulnerable)
	{
		if (dmg >= curHealth && curHealth >0)
		{
			curHealth = 0;
			TriggerDeath();
		}
		else
		{
			curHealth -= dmg;
		}
	}
}

void UHealthSystem::Heal(float hlth)
{
	curHealth = curHealth + hlth > maxHealth? maxHealth: curHealth + hlth;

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

