// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DeathScreenWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTUEC_API UDeathScreenWidget : public UUserWidget
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UButton* RestartButton;
	
public:
	virtual void NativeOnInitialized() override;
	
	UFUNCTION()
	void OnRestartButtonClicked();
};
