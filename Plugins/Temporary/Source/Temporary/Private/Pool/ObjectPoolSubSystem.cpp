// Fill out your copyright notice in the Description page of Project Settings.


#include "Pool/ObjectPoolSubSystem.h"
#include "Engine/World.h"
#include "Pool/PooledObject.h"

UObjectPoolSubSystem::UObjectPoolSubSystem()
{
}

void UObjectPoolSubSystem::PostInitialize()
{
	Super::PostInitialize();
	
	UE_LOG(LogTemp, Warning, TEXT("UObjectPoolSubSystem::PostInitialize"));
	
	FActorSpawnParameters SpawnParams;

	//UE_LOG(LogTemp, Warning, TEXT("추가됨"));

	
	//액터의 종류
	for (int32 PoolIndex = 0; PoolIndex < PooledObjectData.Num(); PoolIndex++)
	{
		//실제 컴포넌트가 들어갈 공간
		FSingleObjectPool CurrentpoolIndex;
		SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[PoolIndex].ActorName));
		
		//내가 생성한 이름을 최대한 사용해달라
		SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
		
		// 좌표 충돌 무시하고 배치 -> 비활성화 상태이므로
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
		
		//몇개를 만들어줄지
		for (int32 ObjectIndex = 0; ObjectIndex < PooledObjectData[PoolIndex].PoolSize; ObjectIndex++)
		{
			//스폰
			AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[PoolIndex].ActorTemplate, &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);
			
			//외부 이름 재설정
			SpawnedActor->SetActorLabel(SpawnedActor->GetName());
			
			//컴포넌트 만들기
			UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
			
			//기능적 등록
			PoolComp->RegisterComponent();
			
			SpawnedActor->AddInstanceComponent(PoolComp);
			
			//컴포넌트 초기화
			PoolComp->Init(this);
			
			//방금 만들어준 컴포넌트를 저장중
			CurrentpoolIndex.PooledObjects.Add(PoolComp);
			
			SpawnedActor->SetActorHiddenInGame(true);
			SpawnedActor->SetActorEnableCollision(false);
			SpawnedActor->SetActorTickEnabled(false);
		}
		
		//컴포넌트 뭉치 저장
		// UE_LOG(LogTemp, Warning, TEXT("추가됨"));

		Pools.Add(CurrentpoolIndex);
	}
}

AActor* UObjectPoolSubSystem::GetPooledActor(FString Name)
{
	int32 PoolCount = Pools.Num();
	
	int32 CurrentPoolIndex = -1;
	for (int32 i = 0; i < PoolCount; i++)
	{
		if (PooledObjectData[i].ActorName == Name)
		{
			CurrentPoolIndex = i;
			break;
		}
	}
	
	// 존재하지 않으면 나가기
	if (CurrentPoolIndex == -1)
	{
		UE_LOG(LogTemp, Warning, TEXT("여기서 걸림"));
		return nullptr;
	}
	
	
	// 존재한다면 해당 인덱스 안에 몇개가 들어가 있는지 확인
	const int32 PooledObjectCount = Pools[CurrentPoolIndex].PooledObjects.Num();
	
	// 여기 안에서 어디부터 사용할 수 있는지 확인
	int32 FirstAvailable = -1;
	
	// 순회
	// 찾은 index 안에서 어디부터 사용 중인지 판단
	for (int i = 0; i < PooledObjectCount; i++)
	{
		// 해당 컴포넌트 안에 오브젝트가 nullptr이 아니라면 타고 들어가기
		if (Pools[CurrentPoolIndex].PooledObjects[i] != nullptr)
		{
			// 컴포넌트가 Active되지 않았다면
			if (Pools[CurrentPoolIndex].PooledObjects[i]->bIsPoolActive == false)
			{
				FirstAvailable = i;
				break;
			}
		}
		else // 사실 호출되면 안되는 분기. ObjectPool의 중간에 삭제된 경우 다시 채워넣음
		{
			RegenItem(CurrentPoolIndex, i);
			FirstAvailable = i;
			break;
		}
	}
	
	// 사용할 수 있는 인덱스를 찾았다!!
	if (FirstAvailable >= 0)
	{
		UPooledObject* ToReturn = Pools[CurrentPoolIndex].PooledObjects[FirstAvailable];
		ToReturn->bIsPoolActive = true;
		
		// 회수 예약, 언제 회수할 지 모르기 때문에 일단 예dir
		OnPoolerCleanup.AddUniqueDynamic(ToReturn, &UPooledObject::RecycleSelf);
		
		AActor* ToReturnActor = ToReturn->GetOwner();
		ToReturnActor->SetActorHiddenInGame(false);
		ToReturnActor->SetActorEnableCollision(true);
		ToReturnActor->SetActorTickEnabled(true);
		
		// 부모를 끊고 월드 최상단으로 간다
		ToReturnActor->AttachToActor(nullptr, FAttachmentTransformRules::SnapToTargetNotIncludingScale);\
		return ToReturnActor;
	}
	
	if (!PooledObjectData[CurrentPoolIndex].bCanGrow)
	{
		return nullptr;
	}
	
	// bCanGrow가 켜져있다.
	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[CurrentPoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	// 스폰
	AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[CurrentPoolIndex].ActorTemplate, &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);
	// 아웃라이너 이름 수정
	SpawnedActor->SetActorLabel(SpawnedActor->GetName());
	
	// 컴포넌트 만들기
	UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
	// 컴포넌트 등록
	PoolComp->RegisterComponent();
	SpawnedActor->AddInstanceComponent(PoolComp);
	
	// 컴포넌트의 주인이 누구인가
	PoolComp->Init(this);
	
	// 만든 거 그냥 꽂아 넣어버리기
	Pools[CurrentPoolIndex].PooledObjects.Add(PoolComp);
	
	PoolComp->bIsPoolActive = true;
	OnPoolerCleanup.AddUniqueDynamic(PoolComp, &UPooledObject::RecycleSelf);
	
	
	return SpawnedActor;
}

void UObjectPoolSubSystem::RecycleActor(AActor* PooledActor)
{
	if (UPooledObject* PooledCompRef
	= Cast<UPooledObject>(PooledActor->GetComponentByClass(UPooledObject::StaticClass())))
	{
		RecyclePooledObject(PooledCompRef);
	}
}

void UObjectPoolSubSystem::RecyclePooledObject(class UPooledObject* PoolCompRef)
{
	OnPoolerCleanup.RemoveDynamic(PoolCompRef, &UPooledObject::RecycleSelf);
	
	// 비 사용중
	PoolCompRef->bIsPoolActive = false;
	
	// 안보이게 만들기
	AActor* ReturningActor = PoolCompRef->GetOwner();
	ReturningActor->SetActorHiddenInGame(false);
	ReturningActor->SetActorEnableCollision(false);
	ReturningActor->SetActorHiddenInGame(false);
}

void UObjectPoolSubSystem::Broadcast_PoolerCleanup()
{
	OnPoolerCleanup.Broadcast();
}


bool UObjectPoolSubSystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if (!Super::ShouldCreateSubsystem(Outer))
	{
		UE_LOG(LogTemp, Log, TEXT("Test1"));
		return false;
	}

	// 2. 현재 메모리에 로드된 클래스 중, 이 C++ 클래스를 상속받은 자식 클래스(블루프린트 등)가 있는지 검사합니다.
	TArray<UClass*> DerivedClasses;
	GetDerivedClasses(GetClass(), DerivedClasses, true);

	// 3. 만약 자식 블루프린트 클래스가 존재한다면, C++ 베이스인 '나 자신'은 생성을 포기(false 반환)합니다.
	// 이렇게 하면 엔진은 C++ 대신 가장 최하위 자식인 블루프린트 클래스를 서브시스템으로 자동 생성하게 됩니다.
	if (DerivedClasses.Num() > 0)
	{
		UE_LOG(LogTemp, Log, TEXT("Test2"));
		return false;
	}
	
	UE_LOG(LogTemp, Log, TEXT("Test3"));

	return true;
}

void UObjectPoolSubSystem::RegenItem(int32 PoolIndex, int32 PositionIndex)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[PoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[PoolIndex].ActorTemplate, &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);
	SpawnedActor->SetActorLabel(SpawnedActor->GetName());
	NewObject<UPooledObject>(SpawnedActor);
	
	UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
	PoolComp->RegisterComponent();
	
	SpawnedActor->AddInstanceComponent(PoolComp);
	PoolComp->Init(this);
	
	Pools[PoolIndex].PooledObjects.Insert(PoolComp, PositionIndex);
	
	SpawnedActor->SetActorHiddenInGame(true);
	SpawnedActor->SetActorEnableCollision(false);
	SpawnedActor->SetActorTickEnabled(false);
}
