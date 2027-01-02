// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"
#include "EnemyAIController.h"

AEnemyCharacter::AEnemyCharacter()
{
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	bUseControllerRotationYaw = false;
}

AActor* AEnemyCharacter::GetNextWayPoint()
{
	if (WayPoints.IsEmpty())
	{
		return nullptr;
	}
	
	AActor* Point = WayPoints[WayPointIndex];
	WayPointIndex = (WayPointIndex + 1) % WayPoints.Num();
	
	return Point;
}
