// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Pool/PooledObjectData.h"
#include "ObjectPoolSubSystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPoolerCleanupSignature);

USTRUCT(BlueprintType)
struct FSingleObjectPool
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<TObjectPtr<class UPooledObject>> PooledObjects;
};


/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class TEMPORARY_API UObjectPoolSubSystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UObjectPoolSubSystem();
	
	// WorldSystem 초기화 이후 시점
	virtual void PostInitialize() override;
	
	// 회수하는 - Delegate
	UPROPERTY()
	FPoolerCleanupSignature OnPoolerCleanup;
	
	// 이름으로 Pooled에 할당된 엑터 반환
	// 외부에서 엑터 사용시 새로 생성하는 대신에 이걸로 받아서 사용.
	UFUNCTION(BlueprintCallable)
	AActor* GetPooledActor(FString Name);
	
	
	// 액터를 넘겨주었을 때 회수 가능하게
	UFUNCTION(BlueprintCallable)
	void RecycleActor(AActor* PooledActor);
	
	
	// 사용 중인 Object를 반환함
	// 반환 -> 보이지 않게 처리하고, 충돌 및 부착을 숨김
	UFUNCTION(BlueprintCallable)
	void RecyclePooledObject(class UPooledObject* PoolCompRef);

	// 전체 회수
	UFUNCTION(BlueprintCallable)
	void Broadcast_PoolerCleanup();

	// Object Pool을 선언
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPooledObjectData> PooledObjectData;

protected:
	// 동일 종류의 PooledObject 묶음
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TArray<FSingleObjectPool> Pools;
	
	// 엔진이 서브시스템을 생성할지 말지 결정하는 함수 오버라이드
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	
private:

	void RegenItem(int32 PoolIndex, int32 PositionIndex);
};
