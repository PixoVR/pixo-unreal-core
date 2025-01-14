// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "Engine/Texture2D.h"

#include "PixoConfigSettings.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlatformSettingsChanged, UPixoConfigSettings*, Settings);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnStaticPlatformSettingsChanged, UPixoConfigSettings*);

UENUM()
namespace ETargetHeadset
{
	enum Type : uint8
	{
		None,
		Other,
		HtcFocus UMETA(DisplayName = "HTC Focus 3"),
		Pico UMETA(DisplayName = "Pico Neo 3/4"),
		HtcBusiness UMETA(DisplayName = "HTC Focus 3 - Business+"),
		Quest UMETA(DisplayName = "Meta Quest"),
	};
}

UCLASS(Config=Game, defaultconfig, Blueprintable)
class PIXOCONFIG_API UPixoConfigSettings : public UObject
{
	GENERATED_UCLASS_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Configuration")
	FOnPlatformSettingsChanged OnSettingsChanged;

	FOnStaticPlatformSettingsChanged OnStaticSettingsChanged;

#if WITH_EDITORONLY_DATA
	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Configuration")
	FOnPlatformSettingsChanged OnEditorSettingsChanged;

	FOnStaticPlatformSettingsChanged OnStaticEditorSettingsChanged;
#endif

	// Add an array, then make ConfigSection an int that has an ArrayClamp pointing to the array
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration")
	TArray<FString> SelectableSections;

	/** Configuration Endpoint */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration")
	FString ConfigURL;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration", meta = (Tooltip = "The settings configuration that is loaded at the start. Leaving this empty will load the default section."))
	FString ConfigSection;

	/** Protocol */
	UPROPERTY(Config, BlueprintReadOnly, Category = "PixoVR|Configuration")
	FString ProtocolVersion;
	
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration", meta = (DisplayName = "Platform Name"))
	FString PlatformName;
	
	UPROPERTY(Config, BlueprintReadOnly, Category = "PixoVR|Configuration", meta = (DisplayName = "Region Icon URL"))
	FString IconURL;
	
	UPROPERTY(Config, VisibleAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration")
	FString Region;
	
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR|Configuration", meta = (DisplayName = "Selected Headset"))
	TEnumAsByte<ETargetHeadset::Type> HeadsetType;

	UPROPERTY(Config, BlueprintReadOnly, Category = "PixoVR|Configuration", meta = (DisplayName = "Dev Mode"))
	bool bDevMode;

	// Base Platform Information

	/** Platform Endpoint */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration|Platform")
	FString PlatformURL;

	/** Module ID */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration|Platform", meta = (DisplayName = "Module ID", Tooltip = "Module ID is set manually."))
	int ModuleId;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration|Platform", meta = (DisplayName = "Module Version", Tooltip = "Module Version is set manually."))
	FString ModuleVersion;

	/** Sync versioning */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration|Platform", meta = (DisplayName = "Sync Module Version", Tooltip = "If sync is enabled, this will make the Android and Project version match the Module version."))
	bool bSyncVersion;

	// Extended Platform Data

	/** Module List URL Format */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Configuration|Extended Platform")
	FString ModuleListURLFormat;
	
	// Multiplayer Settings
	
	/** Is Multiplayer Configuration Available -  */
	UPROPERTY(Config, VisibleAnywhere, BlueprintReadOnly, Category = "PixoVR|Multiplayer", meta = (DisplayName = "Is Multiplayer Configuration Available"))
	bool bIsMultiplayerConfigAvailable;

	/** Is Multiplayer Enabled */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Multiplayer", meta = (DisplayName = "Is Multiplayer Enabled"))
	bool bIsMultiplayerEnabled;

	/** Override Server Match Version */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Multiplayer", meta = (InlineEditConditionToggle))
	bool bServerVersionMatchModule;
	
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Multiplayer", meta = (DisplayName = "Server Match Version", EditCondition = "!bServerVersionMatchModule"))
	FString ServerMatchVersion;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Multiplayer")
	FString MatchmakingURL;

	// Voice Chat Settings

	/** Is Voice Chat Enabled */
	UPROPERTY(Config, VisibleAnywhere, BlueprintReadOnly, Category = "PixoVR|Voice Chat", meta = (DisplayName = "Is Voice Chat Configuration Available"))
	bool bIsVoiceChatConfigAvailable;

	/** Is Voice Chat Enabled */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Voice Chat")
	bool bIsVoiceChatEnabled;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Voice Chat")
	FString VoiceServerURL;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Voice Chat")
	FString VoiceAccessKey;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Voice Chat")
	FString VoiceTokenAudience;

	// This is the map that's seen when we start without authentication.
	// This would be what you think of as the "Game Default Map", before it became
	// the PL_AuthenticatedLaunch map.  This is probably a title card or logo.
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Maps", meta = (AllowedClasses = "/Script/Engine.World"))
	FSoftObjectPath FirstMap;

	// This map is shown when you log out.  In this case, we probably want to skip
	// any title card and go straight to a login.  The authtoken and credentials are
	// desroyed before entering this map.
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Maps", meta = (AllowedClasses = "/Script/Engine.World"))
	FSoftObjectPath LoginMap;

	// kind of gross to hardcode a path, but 99% of the time, that's the value you want.
	// actually, an initializer won't work, because it won't compile on android with a raw string
	// or a TEXT string, it would seem.  So it's just a tooltip for now.
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Maps", meta = (MetaClass="/Script/Engine.Actor", BlueprintBaseOnly, Tooltip = "For VR_Pawn, which blueprint to spawn for login.\n\nThis wants to be a subclass of BP_Login, but doesn't have to be:\n/PixoAssets/UI/Login/BP_Login"))
	FSoftClassPath LoginUI;

	// This is the first map that's seen if we are authenticated, which is the map you
	// would see after you log in.
	// 
	// Notice that if we are in multiplayer, we will attempt to start a multiplayer session,
	// in which case the "Server Default Map" takes precedence after joining, and we never
	// actually go to this map (unless it happens to be the same map that the server uses).
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Maps", meta = (AllowedClasses = "/Script/Engine.World"))
	FSoftObjectPath AuthenticatedMap;

	/*
	// Bonfire Attributes
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Bonfire", meta = (Tooltip = "For launches forwarding to a Bonfire book, this field can be used."))
	FString BookCode;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "PixoVR|Bonfire", meta = (DisplayName="Player APK", Tooltip="The player APK to launch when opening a book."))
	FString PlayerAPK;
	*/


public:
#if WITH_EDITORONLY_DATA
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

	virtual void UpdateVersion(const TArray<FString>& VersionParts);
#endif

	bool CheckVersionString(FString VersionString) const;

private:
	bool GetModuleVersionArray(FString Version, TArray<FString>& ModuleVersionArray) const;
};
