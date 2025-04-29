// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthSystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);

/// <summary>
/// A class for handling health.
/// </summary>
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SSMUNREAL_API UHealthSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UHealthSystem();
	// max health
	UPROPERTY(EditAnywhere, Category="Health")
	float maxHealth;
	// current health
	UPROPERTY(EditAnywhere, Category="Health")
	float curHealth;
	// Invulnerability status
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Transient, Category="Health")
	bool bIsInvulnerable = false;

	// Death Event
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnDeath OnDeath;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(
		float DeltaTime,
		ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

	// Taking Damage
	UFUNCTION(BlueprintCallable)
	void TakeDamage(float dmg);

	// Taking Damage
	UFUNCTION(BlueprintCallable)
	void Heal(float hlth);

	void TriggerDeath();

	UFUNCTION(BlueprintPure)
	float GetCurrentHealth() const { return curHealth; };

	UFUNCTION(BlueprintPure)
	float GetMaxHealth() const { return maxHealth; };

	UFUNCTION(BlueprintPure)
	float GetHealthRatio() const { return curHealth / maxHealth; };

	UFUNCTION(BlueprintCallable)
	float SetCurrentHealth(float cHealth)
	{
		curHealth = cHealth;
		return curHealth;
	};

	UFUNCTION(BlueprintCallable)
	float SetMaxHealth(float mHealth, bool heal)
	{
		maxHealth = mHealth;
		curHealth = heal ? mHealth : curHealth;
		return maxHealth;
	};

	/**
	 * @brief Resets the current health to the maximum health.
	 * @return The new current health.
	 */
	UFUNCTION(BlueprintCallable)
	UPARAM(DisplayName="Health")
	float ResetHealth();

	/**
	 * @brief Kills the actor regardless of current health or invulnerability
	 * status.
	 */
	UFUNCTION(BlueprintCallable)
	void ForceKill();
};
