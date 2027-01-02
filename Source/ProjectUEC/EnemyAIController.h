// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIController.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTUEC_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	class UBehaviorTree* BehaviorTree;
	UPROPERTY(VisibleAnywhere, Category = "AI")
	class UBehaviorTreeComponent* BehaviorTreeComp;
	
public:
	AEnemyAIController();
	
	virtual void OnPossess(APawn* InPawn) override;
};
