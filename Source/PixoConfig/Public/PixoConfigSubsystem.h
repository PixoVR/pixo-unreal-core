
// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "PixoConfigSettings.h"
#include "PixoConfigSubsystem.generated.h"

UCLASS(BlueprintType, Blueprintable, DisplayName = "PixoVR Config")
class PIXOCONFIG_API UPixoConfigSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:
	UPixoConfigSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	bool SetActiveConfiguration(const FString& Configuration);

	UPixoConfigSettings* GetCurrentConfiguration();

public:
	void AddJsonToPackage();
	void LoadFromConfigJson();

	UPixoConfigSettings* GetSettingsFromRegion(const FString& Region);

private:

	void PopulateSettings();

	TSharedPtr<FJsonObject> ConfigurationJsonObject;
};