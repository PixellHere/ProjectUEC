// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_FindNextWaypoint.h"
#include "AIController.h"
#include "EnemyCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBTTask_FindNextWaypoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController != nullptr)
	{
		AEnemyCharacter* EnemyCharacter = Cast<AEnemyCharacter>(AIController->GetPawn());
		
		if (EnemyCharacter != nullptr)
		{
			AActor* Point = EnemyCharacter->GetNextWayPoint();
			
			if (Point != nullptr)
			{
				UBlackboardComponent* BlackboardComponent = OwnerComp.GetBlackboardComponent();
				
				if (BlackboardComponent != nullptr)
				{
					BlackboardComponent->SetValueAsVector(GetSelectedBlackboardKey(), Point->GetActorLocation());
					return EBTNodeResult::Succeeded;
				}
			}
		}
	}
	
	return EBTNodeResult::Failed;
}
