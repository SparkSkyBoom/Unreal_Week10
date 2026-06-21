// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FTemporaryModule : public IModuleInterface
{
public:
	/** 플러그인이 메모리에 로드될 때 호출 */
	virtual void StartupModule() override;
	
	/** 플러그인이 언로드될 때 호출 */
	virtual void ShutdownModule() override;
};