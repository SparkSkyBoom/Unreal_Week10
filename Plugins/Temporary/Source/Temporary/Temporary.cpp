// Fill out your copyright notice in the Description page of Project Settings.


#include "Temporary.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE( FDefaultGameModuleImpl, Temporary, "Temporary" );

void FTemporaryModule::StartupModule()
{
	IModuleInterface::StartupModule();
	
	UE_LOG(LogTemp, Log, TEXT("FTemporaryModule::StartupModule()"));
	
}

void FTemporaryModule::ShutdownModule()
{
	IModuleInterface::ShutdownModule();
	
	UE_LOG(LogTemp, Log, TEXT("FTemporaryModule::ShutdownModule()"));
}
