// Fill out your copyright notice in the Description page of Project Settings.


#include "MainPlayerController.h"

#include "CharacterBase.h"
#include "EnhancedInputSubsystems.h"
#include "MainHUDWidget.h"
#include "DeathScreenWidget.h"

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

void AMainPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ACharacterBase* PossessedCharacter = Cast<ACharacterBase>(InPawn);
	if (PossessedCharacter == nullptr)
	{
		return;
	}
	
	if (HUDWidgetClass != nullptr)
	{
		HUDWidget = CreateWidget<UMainHUDWidget>(this, HUDWidgetClass);
		if (HUDWidget != nullptr)
		{
			HUDWidget->InitializeHUD(PossessedCharacter);
			HUDWidget->AddToViewport();
		}
	}

	PossessedCharacter->OnDeath.AddDynamic(this, &AMainPlayerController::HandleDeath);
}

void AMainPlayerController::HandleDeath()
{
	if (HUDWidget != nullptr)
	{
		HUDWidget->RemoveFromParent();
	}
	
	if (DeathScreenWidgetClass != nullptr)
	{
		DeathScreenWidget = CreateWidget<UDeathScreenWidget>(this, DeathScreenWidgetClass);
		if (DeathScreenWidget != nullptr)
		{
			DeathScreenWidget->AddToViewport();
			SetShowMouseCursor(true);
			SetInputMode(FInputModeUIOnly());
		}
	}
}


