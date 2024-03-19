// Copyright 2022 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PixoConfigSubsystem.h"
#include "PixoConfigLibrary.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, DisplayName = "PixoVR Config")
class PIXOCONFIG_API UPConfigLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Configuration")
	static bool SetActiveConfiguration(const FString& Configuration);

	UFUNCTION(BlueprintPure, BlueprintCallable, Category = "PixoVR|Configuration")
	static UPixoConfigSettings* GetCurrentConfiguration();

	UFUNCTION(BlueprintPure, BlueprintCallable, Category = "PixoVR|Configuration")
	static FString GetCurrentPlatform();

	UFUNCTION(BlueprintPure, BlueprintCallable, Category = "PixoVR|Configuration")
	static FString GetHMDDeviceModel();

	UFUNCTION(BlueprintPure, BlueprintCallable, Category = "PixoVR|Configuration")
	static FString GetHMDDeviceName();

public:

	static inline UPixoConfigSubsystem* GetConfig()
	{
		static UPixoConfigSubsystem* Subsystem = GEngine->GetEngineSubsystem<UPixoConfigSubsystem>();
		return Subsystem;
	}
};