// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PooledObject.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TEMPORARY_API UPooledObject : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPooledObject();

	void Init(class UObjectPoolSubSystem* Owner);
	
	UFUNCTION(BlueprintCallable)
	void RecycleSelf();
	
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	bool bIsPoolActive;

private:
	// 이 객체를 갖고 있는 주인
	TObjectPtr<class UObjectPoolSubSystem> ObjectPoolOwner;

	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
	
};
