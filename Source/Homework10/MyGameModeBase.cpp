// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameModeBase.h"
#include "Engine/TargetPoint.h"
#include "Test/SelfDestructActor.h"

AMyGameModeBase::AMyGameModeBase()
{
	PrimaryActorTick.bCanEverTick = false;
	ActorClassToSpawn = nullptr;
}

void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (!GetWorld())
	{
		return;
	}
	
	if (!ActorClassToSpawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not Setting ActorClassToSpawn"));
		return;
	}
	
	if (SpawnTargetPoints.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("There is no Target Points"));
		return;
	}
	
	for (const TSoftObjectPtr<ATargetPoint>& TargetPoint : SpawnTargetPoints)
	{
		if (!TargetPoint)
		{
			continue;
		}

		FVector SpawnLocation = TargetPoint->GetActorLocation();
		FRotator SpawnRotation = TargetPoint->GetActorRotation();

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		ASelfDestructActor* NewActor = GetWorld()->SpawnActor<ASelfDestructActor>(
			ActorClassToSpawn,
			SpawnLocation,
			SpawnRotation,
			SpawnParams
		);

		if (NewActor)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green,
				FString::Printf(TEXT("Successfully Spawned [%s] at [%s]"), 
					*ActorClassToSpawn->GetName(), *TargetPoint->GetName()));
		}
	}
	
}
