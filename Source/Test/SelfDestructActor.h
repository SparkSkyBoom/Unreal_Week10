#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SelfDestructActor.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(SelfDestructActor, Display, All);

UCLASS()
class TEST_API ASelfDestructActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASelfDestructActor();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "LifeCycle", meta = (ClampMin = "0.0"))
	float LifespanDuration;
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
private:
	FTimerHandle DestroyTimerHandle;
	
	void OnLifespanExpired();

};
