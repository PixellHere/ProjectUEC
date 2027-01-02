// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "EnemyCharacter.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTUEC_API AEnemyCharacter : public ACharacterBase
{
	GENERATED_BODY()
	
	UPROPERTY(EditInstanceOnly, Category="WayPoints")
	TArray<AActor*> WayPoints;
	
	int32 WayPointIndex = 0;
	
public:
	AEnemyCharacter();
	
	AActor* GetNextWayPoint();
	
};
