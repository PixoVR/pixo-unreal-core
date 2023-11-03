// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "Engine/Texture2D.h"
#include "PPlatformCoreSettings.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlatformSettingsChanged, UPPlatformCoreSettings*, Settings);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnStaticPlatformSettingsChanged, UPPlatformCoreSettings*);

UCLASS(config = Game, defaultconfig)
class PIXOPLATFORMCORE_API UPPlatformCoreSettings : public UObject
{
	GENERATED_UCLASS_BODY()

public:

	UPROPERTY(BlueprintAssignable, Category = "Apex|Event")
	FOnPlatformSettingsChanged OnSettingsChanged;

	FOnStaticPlatformSettingsChanged OnStaticSettingsChanged;

	// Add an array, then make ConfigSection an int that has an ArrayClamp pointing to the array
	UPROPERTY(VisibleAnywhere, Category = "PixoVR Platform")
	TArray<FString> SelectableSections;

	/** Configuration Endpoint */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform")
	FString ConfigURL;

	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform", meta = (Tooltip = "The settings configuration that is loaded at the start. Leaving this empty will load the default section."))
	FString ConfigSection;

	/** Protocol */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Configuration")
	FString ProtocolVersion;
	
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Configuration", meta = (DisplayName = "Platform Name"))
	FString PlatformName;
	
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Configuration", meta = (DisplayName = "Region Icon URL"))
	FString IconURL;
	
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Configuration")
	FString Region;
	
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Configuration", meta = (DisplayName = "Dev Mode"))
	bool bDevMode;

	// Base Platform Information

	/** Platform Endpoint */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Core Platform")
	FString PlatformURL;

	/** Module ID */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Core Platform", meta = (DisplayName = "Module ID", Tooltip = "Module ID is set manually."))
	int ModuleId;

	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Core Platform", meta = (DisplayName = "Module Version", Tooltip = "Module Version is set manually."))
	FString ModuleVersion;

	/** Sync versioning */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Core Platform", meta = (DisplayName = "Sync Module Version", Tooltip = "If sync is enabled, this will make the Android and Project version match the Module version."))
	bool bSyncVersion;

	// Extended Platform Data

	/** Module List URL Format */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Extended Platform")
	FString ModuleListURLFormat;
	
	// Multiplayer Settings
	
	/** Is Multiplayer Enabled */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Multiplayer", meta = (DisplayName = "Is Multiplayer Enabled"))
	bool bIsMultiplayerEnabled;

	/** Override Server Match Version */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Multiplayer", meta = (InlineEditConditionToggle))
	bool bServerVersionMatchModule;
	
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Multiplayer", meta = (DisplayName = "Server Match Version", EditCondition = "!bServerVersionMatchModule"))
	FString ServerMatchVersion;

	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Multiplayer")
	FString MatchmakingURL;

	// Voice Chat Settings

	/** Is Voice Chat Enabled */
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Voice Chat")
	bool bIsVoiceChatEnabled;

	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Voice Chat")
	FString VoiceServerURL;

	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Voice Chat")
	FString VoiceAccessKey;

	UPROPERTY(Config, EditAnywhere, Category = "PixoVR Platform|Voice Chat")
	FString VoiceTokenAudience;

public:
#if WITH_EDITORONLY_DATA
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

	virtual void UpdateVersion(const TArray<FString>& VersionParts);
#endif

	bool CheckVersionString(FString VersionString) const;

private:
	bool GetModuleVersionArray(FString Version, TArray<FString>& ModuleVersionArray) const;
};
