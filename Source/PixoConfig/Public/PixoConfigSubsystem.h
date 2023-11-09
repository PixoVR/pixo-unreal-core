
// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"

#include "PixoConfigSubsystem.generated.h"

UCLASS(BlueprintType, Blueprintable, DisplayName = "PixoVR Config Subsystem")
class PIXOCONFIG_API UPixoConfigSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:
	UPixoConfigSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Configuration")
	bool TryChangeSettingsSection(const FString& Section);

	UFUNCTION(BlueprintPure, BlueprintCallable, Category = "PixoVR|Configuration")
	UPixoConfigSettings* GetCurrentConfig();

public:
	void AddJsonToPackage();
	void LoadFromConfigJson();

	bool GetSettingsFromRegion(const FString& Region);
private:

	void PopulateSettings();

	TSharedPtr<FJsonObject> ConfigurationJsonObject;
};