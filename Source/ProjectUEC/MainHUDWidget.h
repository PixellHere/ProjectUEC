// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "Blueprint/UserWidget.h"
#include "MainHUDWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTUEC_API UMainHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UProgressBar* HealthBar;
	UPROPERTY(meta = (BindWidget))
	class UProgressBar* StaminaBar;
	
public:
	
	UFUNCTION(Category = "HUD")
	void SetHealthBar(float Health, float MaxHealth);
	
	UFUNCTION(Category = "HUD")
	void SetStaminaBar(float Stamina, float MaxStamina);
	
	void InitializeHUD(ACharacterBase* Character);
};
