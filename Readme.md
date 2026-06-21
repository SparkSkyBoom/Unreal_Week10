# 언리얼 모듈과 플러그인

## 필수 구현 기능

### 새 모듈 생성 및 실행

Source
    - Test (Dir)
        - Test.Build.cs
        - Test.cpp
        - Test.h

Test.cpp와 Test.h는 모듈 기본파일

Test.cpp 파일 하단에

```C++
IMPLEMENT_MODULE(FDefaultModuleImpl, Test);
```

매크로를 작성하여 작성하여 Test 모듈을 엔진에 등록함
클래스 선언부에 TEST_API 매크로를 사용하여 Test 모듈 내부의 클래스를 외부에서 참조 및 호출이 가능하도록 함


프로젝트에서 인식이 가능하도록, .uproject의 Modules 리스트에 Test 모듈을 추가함

```
    // *.uproject    
	"Modules": [
		{
			"Name": "Homework10",
			"Type": "Runtime",
			"LoadingPhase": "Default",
			"AdditionalDependencies": [
				"Engine"
			]
		},
		{
			"Name": "Test",
			"Type": "Runtime",
			"LoadingPhase": "PreDefault"
		}
	],
```

*.Target.cs 및 *Editor.Target.cs에도 Test 모듈을 추가
```C#

public class Homework10Target : TargetRules
{
	public Homework10Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;

		ExtraModuleNames.AddRange( new string[] { "Homework10", "Test" } );
	}
}


public class Homework10EditorTarget : TargetRules
{
	public Homework10EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;

		ExtraModuleNames.AddRange( new string[] { "Homework10", "Test" } );
	}
}


```




### 모듈 간 상호작용 구현

확인 방법 : Primary 모듈에서 Test 모듈에 속한 Custom Actor을 생성함.

1. Test 모듈에 Actor를 상속받는 클래스를 작성
- N초 뒤에 Self로 삭제되는 ASelfDestructActor을 작성

```C++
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
```

2. 주 모듈 (Homework10)에 Test 모듈을 참조할 수 있도록 등록함.

```c#
    /* Test 추가 */
	PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "Test" });
```


3. 주 모듈에 GameModeBase를 상속한 클래스를 만들어 게임 시작시 Test 모듈에 등록된 Actor을 Spawn 함.
BP로 상속하여 Editor상에서 Detail 패널을 통해 파라미터를 수정함.

```C++
class HOMEWORK10_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AMyGameModeBase();
	
protected:
	virtual void BeginPlay() override;
	
public:
    // Level에 배치 후, TargetPoint를 추가함.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnSettings")
	TArray<TSoftObjectPtr<ATargetPoint>> SpawnTargetPoints;

    // ASelfDestructActor를 상속한 BP또한 생성할 수 있도록 생성할 수 있는 클래스를 추가함
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnSettings")
	TSubclassOf<ASelfDestructActor> ActorClassToSpawn;
};
```


### Temporary 플러그인 작성
- 루트폴더인, HOMEWORK10에 Plugins 폴더 생성

Plugins
- Source (Dir)
    - Temporary.Build.cs
    - Temporary.cpp
    - Temporary.h
Temporary.uplugin

- 플러그인에 대한 메타 데이터 작성
```
// Temporary.uplugin
{
  "FileVersion": 3,
  "Version": 1,
  "VersionName": "1.0",
  "FriendlyName": "Temporary",
  "Description": "Temporary 플러그인",
  "Category": "Other",
  "CreatedBy": "SparkSkyBoom",
  "CreatedByURL": "",
  "DocsURL": "",
  "MarketplaceURL": "",
  "SupportURL": "",
  "CanContainContent": true,
  "IsBetaVersion": false,
  "IsExperimentalVersion": false,
  "Installed": false,
  "Modules": [
    {
      "Name": "Temporary",
      "Type": "Runtime",
      "LoadingPhase": "Default"
    }
  ]
}
```

- 플러그인 Build.cs 작성

```C#
public class Temporary : ModuleRules
{
	public Temporary(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });

		PrivateDependencyModuleNames.AddRange(new string[] {  });
		
		/**
         * 도전과제에서 플러그인에 새로운 클래스를 만들어 볼 때 사용함
         *
		 * Public, Private 폴더 추가해서 플러그인 내부에서 include 함수 호출시 인식되게 하기
		 * 
		 */		
		PublicIncludePaths.AddRange(new string[] {
			Path.Combine(ModuleDirectory, "Public")
		});
        
		PrivateIncludePaths.AddRange(new string[] {
			Path.Combine(ModuleDirectory, "Private")
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
```

- 플러그인 헤더파일에

```C++
class FTemporaryModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	
	virtual void ShutdownModule() override;
};
```
작성 후에, 구현부 완료 -> 로그만 찍음

이후, 언리얼 plugin에서 Temporary 플러그인을 추가하여 정상적으롣 동작하는 것 확인


## 도전 기능 구현

- SubSystem으로 만든 ObjectPooling System 관련 클래스들을 만들고, 에디터상에서 이러한 요소가 정상 동작하는지 확인함