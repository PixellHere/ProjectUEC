// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "InputActionValue.h"
#include "MainCharacter.generated.h"

UCLASS()
class PROJECTUEC_API AMainCharacter : public ACharacterBase
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, Category="Components")
	class USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, Category="Components")
	class UCameraComponent* Camera;
	
	UPROPERTY(EditAnywhere, Category="Input")
	class UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, Category="Input")
	class UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, Category="Input")
	class UInputAction* LookAction;
	UPROPERTY(EditAnywhere, Category="Input")
	class UInputAction* SprintAction;

public:
	// Sets default values for this character's properties
	AMainCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void Move(const FInputActionValue& InputActionValue);
	void Look(const FInputActionValue& InputActionValue);
	

};
