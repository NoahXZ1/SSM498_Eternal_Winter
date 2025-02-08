#include "AI_Module/public/AI_ModuleModule.h"

#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FAI_Module, AI_Module);

void FAI_Module::StartupModule()
{
}

void FAI_Module::ShutdownModule()
{
}

DEFINE_LOG_CATEGORY(LogAI);