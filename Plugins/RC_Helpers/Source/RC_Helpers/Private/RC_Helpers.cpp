// Copyright Epic Games, Inc. All Rights Reserved.

#include "RC_Helpers.h"

#define LOCTEXT_NAMESPACE "FRC_HelpersModule"

void FRC_HelpersModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

void FRC_HelpersModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FRC_HelpersModule, RC_Helpers)