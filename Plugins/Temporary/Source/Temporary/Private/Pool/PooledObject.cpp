// Fill out your copyright notice in the Description page of Project Settings.


#include "Pool/PooledObject.h"
#include "Pool/ObjectPoolSubSystem.h"

UPooledObject::UPooledObject()
: bIsPoolActive(false),
ObjectPoolOwner(nullptr)
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UPooledObject::Init(UObjectPoolSubSystem* Owner)
{
	ObjectPoolOwner = Owner;
}

void UPooledObject::RecycleSelf()
{
	if (ObjectPoolOwner)
	{
		ObjectPoolOwner->RecyclePooledObject(this);
	}
}


void UPooledObject::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	// Component 삭제시 등록되어 있던 Cleanup Delegate도 삭제
	ObjectPoolOwner->OnPoolerCleanup.RemoveDynamic(this, &UPooledObject::RecycleSelf);
	
	Super::OnComponentDestroyed(bDestroyingHierarchy);
}
