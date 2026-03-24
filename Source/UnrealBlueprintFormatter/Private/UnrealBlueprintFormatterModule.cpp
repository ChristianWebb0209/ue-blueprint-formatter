#include "Modules/ModuleManager.h"

class FUnrealBlueprintFormatterModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override {}
	virtual void ShutdownModule() override {}
};

IMPLEMENT_MODULE(FUnrealBlueprintFormatterModule, UnrealBlueprintFormatter)
