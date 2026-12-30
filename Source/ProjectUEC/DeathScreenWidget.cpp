// Fill out your copyright notice in the Description page of Project Settings.


#include "DeathScreenWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UDeathScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	RestartButton->OnClicked.AddDynamic(this, &UDeathScreenWidget::OnRestartButtonClicked);
}

void UDeathScreenWidget::OnRestartButtonClicked()
{
	APlayerController* PlayerController = GetOwningPlayer();
	if (PlayerController == nullptr)
	{
		return;
	}
	
	PlayerController->SetInputMode(FInputModeGameOnly());
	
	FString LevelName = UGameplayStatics::GetCurrentLevelName(this);
	UGameplayStatics::OpenLevel(this, FName(*LevelName));
}
