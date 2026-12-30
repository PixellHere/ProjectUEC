// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ACharacterBase::ACharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	MaxHealth = 100.0f;
	MaxStamina = 100.0f;
	StaminaUsage = 6.0f;
	StaminaRegeneration = 2.0f;
	StaminaRegenerationPauseTime = 3.0f;
	StaminaRegenerationPause = 0.0f;
	WalkSpeed = 300.0f;
	RunSpeed = 500.0f;
	bIsRunning = false;
	
	GetMesh()->SetRelativeLocationAndRotation(
		FVector(0.0f, 0.0f, -90.0f), FRotator(0.0f, -90.0f, 0.0));
}

// Called when the game starts or when spawned
void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (Movement != nullptr)
	{
		Movement->MaxWalkSpeed = WalkSpeed;
	}
	
}

// Called every frame
void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	float Velocity = GetVelocity().Size2D();
	bool IsFalling = false;
	
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (Movement != nullptr)
	{
		IsFalling = Movement->IsFalling();
	}
	
	StaminaRegenerationPause -= DeltaTime;
	StaminaRegenerationPause = FMath::Clamp(StaminaRegenerationPause, 0.0f, StaminaRegenerationPauseTime);
	
	if (Velocity != 0.0f && bIsRunning)
	{
		if (!IsFalling)
		{
			SetStamina(Stamina - StaminaUsage*DeltaTime);
		}
		
		if (Stamina == 0.0f)
		{
			StopRunning();
		}
	} else
	{
		if (StaminaRegenerationPause == 0.0f)
		{
			SetStamina(Stamina + StaminaRegeneration*DeltaTime);
		}
	}
}

void ACharacterBase::Die()
{
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (Movement != nullptr)
	{
		Movement->DisableMovement();
	}
	OnDeath.Broadcast();
}

float ACharacterBase::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
                                 class AController* EventInstigator, AActor* DamageCauser)
{
	const float HealthBefore = Health;
		
	if (!IsDead())
	{
		Health -= Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
		Health = FMath::Clamp(Health, 0.0f, MaxHealth);
		OnDamaged.Broadcast(Health, MaxHealth);
		
		if (Health <= 0.f)
		{
			Die();
		}
	}
		
	return HealthBefore-Health;
}

void ACharacterBase::StartRunning()
{
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (Movement != nullptr)
	{
		Movement->MaxWalkSpeed = RunSpeed;
		bIsRunning = true;
	}
}

void ACharacterBase::StopRunning()
{
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (Movement != nullptr)
	{
		Movement->MaxWalkSpeed = WalkSpeed;
		if (bIsRunning)
		{
			StaminaRegenerationPause = StaminaRegenerationPauseTime;
		}
		bIsRunning = false;
	}
}

void ACharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	Health = MaxHealth;
	Stamina = MaxStamina;
}
