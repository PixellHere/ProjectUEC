// Fill out your copyright notice in the Description page of Project Settings.


#include "MainPlayerController.h"
#include "EnhancedInputSubsystems.h"

void AMainPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UEnhancedInputLocalPlayerSubsystem* LocalPlayerSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (LocalPlayerSubsystem != nullptr)
	{
		for (UInputMappingContext* Context : DefaultMappingContexts)
		{
			LocalPlayerSubsystem->AddMappingContext(Context, 0);
		}
	}
}

void AMainPlayerController::BeginPlay()
{
	Super::BeginPlay();
}


