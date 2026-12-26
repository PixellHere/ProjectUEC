// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UCharacterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	if (TryGetPawnOwner() != nullptr)
	{
		CharacterBase = Cast<ACharacterBase>(TryGetPawnOwner());
	}
}

void UCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	if (CharacterBase == nullptr)
	{
		if (TryGetPawnOwner() != nullptr)
		{
			CharacterBase = Cast<ACharacterBase>(TryGetPawnOwner());
		}
		
		if (CharacterBase == nullptr)
		{
			return;
		}
	}
	
	Speed = CharacterBase->GetVelocity().Size2D();
	
	UCharacterMovementComponent* Movement = CharacterBase->GetCharacterMovement();
	if (Movement != nullptr)
	{
		bIsFalling = Movement->IsFalling();
	}
	
	Direction = UKismetAnimationLibrary::CalculateDirection(CharacterBase->GetVelocity(), CharacterBase->GetActorRotation());
}
