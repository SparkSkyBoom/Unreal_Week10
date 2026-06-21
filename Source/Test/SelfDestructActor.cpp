#pragma once

#include "SelfDestructActor.h"

DEFINE_LOG_CATEGORY(SelfDestructActor);

// Sets default values
ASelfDestructActor::ASelfDestructActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	LifespanDuration = 1.0f;

}

// Called when the game starts or when spawned
void ASelfDestructActor::BeginPlay()
{
	Super::BeginPlay();
	
	UE_LOG(SelfDestructActor, Display, TEXT("SelfDestructActor is Spawned"));
	
	// 0.0f 이상인 경우 무한생존
	if (LifespanDuration > 0.0f)
	{
		GetWorldTimerManager().SetTimer(
			DestroyTimerHandle, 
			this, 
			&ASelfDestructActor::OnLifespanExpired,
			LifespanDuration,
			false
			);
	}
}

void ASelfDestructActor::OnLifespanExpired()
{
	UE_LOG(SelfDestructActor, Display, TEXT("SelfDestructActor is Destroyed After %f Seconds"), LifespanDuration);
	Destroy();
}

