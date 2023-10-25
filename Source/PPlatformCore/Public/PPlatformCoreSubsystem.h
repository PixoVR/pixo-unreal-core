// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "PPlatformCoreSubsystem.generated.h"

UCLASS(BlueprintType, Blueprintable, DisplayName = "PixoVR Platfor Core Subsystem")
class PIXOPLATFORMCORE_API UPPlatformCoreSubsystem : public UEngineSubsystem
{
    GENERATED_BODY()

public:
    UPPlatformCoreSubsystem();

    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    UFUNCTION(BlueprintCallable, Category = "Pixo Platform")
    bool TryChangeSettingsSection(const FString& Section);

public:
    void AddJsonToPackage();
    void LoadFromConfigJson();

    bool GetSettingsFromRegion(const FString& Region);
private:

    void PopulateSettings();

    TSharedPtr<FJsonObject> ConfigurationJsonObject;
};