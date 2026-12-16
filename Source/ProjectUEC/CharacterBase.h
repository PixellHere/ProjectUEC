// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharacterBase.generated.h"

UCLASS()
class PROJECTUEC_API ACharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stats")
	float MaxHealth;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stats")
	float Health;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stats")
	float MaxStamina;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stats")
	float Stamina;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stats")
	float StaminaUsage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stats")
	float StaminaRegeneration;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stats")
	float StaminaRegenerationPauseTime;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stats")
	float StaminaRegenerationPause;
	
	virtual void Die();
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float WalkSpeed;
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float RunSpeed;
	
	UPROPERTY(VisibleAnywhere, Category="Movement")
	bool bIsRunning;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintPure, Category="Stats")
	float GetMaxHealth() const
	{
		return MaxHealth;
	}
	
	UFUNCTION(BlueprintPure, Category="Stats")
	float GetHealth() const
	{
		return Health;
	}
	
	UFUNCTION(BlueprintPure, Category="Stats")
	float GetMaxStamina() const
	{
		return MaxStamina;
	}
	
	UFUNCTION(BlueprintPure, Category="Stats")
	float GetStamina() const
	{
		return Stamina;
	}
	
	UFUNCTION(BlueprintPure, Category="Stats")
	bool IsDead() const
	{
		return Health <= 0.f;
	}
	
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
	virtual void StartRunning();
	virtual void StopRunning();
};
