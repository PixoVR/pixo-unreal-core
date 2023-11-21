// Copyright 2022 PixoVR Corp. All Rights Reserved.

#include "PixoConfigLibrary.h"
#include "Interfaces/IPluginManager.h"

bool UPConfigLibrary::SetActiveConfiguration(const FString& Configuration)
{
	return GetConfig()->SetActiveConfiguration(Configuration);
}

UPixoConfigSettings* UPConfigLibrary::GetCurrentConfiguration()
{
	return GetConfig()->GetCurrentConfiguration();
}
