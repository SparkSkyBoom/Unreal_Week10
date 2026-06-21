// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"


class ATargetPoint;
class ASelfDestructActor;

/**
 * 
 */
UCLASS()
class HOMEWORK10_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AMyGameModeBase();
	
protected:
	virtual void BeginPlay() override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnSettings")
	TArray<TSoftObjectPtr<ATargetPoint>> SpawnTargetPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnSettings")
	TSubclassOf<ASelfDestructActor> ActorClassToSpawn;
};
