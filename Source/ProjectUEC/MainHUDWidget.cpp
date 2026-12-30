// Fill out your copyright notice in the Description page of Project Settings.


#include "MainHUDWidget.h"
#include "Components/ProgressBar.h"

void UMainHUDWidget::SetHealthBar(float Health, float MaxHealth)
{
	if (MaxHealth <= 0.0f)
	{
		return;
	}
	
	float PercentHealth = Health / MaxHealth;
	PercentHealth = FMath::Clamp(PercentHealth, 0.0f, 1.0f);
	HealthBar->SetPercent(PercentHealth);
}

void UMainHUDWidget::SetStaminaBar(float Stamina, float MaxStamina)
{
	if (MaxStamina <= 0.0f)
	{
		return;
	}
	
	float PercentStamina = Stamina / MaxStamina;
	PercentStamina = FMath::Clamp(PercentStamina, 0.0f, 1.0f);
	StaminaBar->SetPercent(PercentStamina);
}

void UMainHUDWidget::InitializeHUD(ACharacterBase* Character)
{
	if (Character == nullptr)
	{
		return;
	}
	
	Character->OnDamaged.AddDynamic(this, &UMainHUDWidget::SetHealthBar);
	Character->OnStaminaChanged.AddDynamic(this, &UMainHUDWidget::SetStaminaBar);
	
	SetHealthBar(Character->GetHealth(), Character->GetMaxHealth());
	SetStaminaBar(Character->GetStamina(), Character->GetMaxStamina());
}
