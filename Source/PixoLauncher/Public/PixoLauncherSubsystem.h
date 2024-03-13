// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"

#if PLATFORM_ANDROID
#include "Android/AndroidJNI.h"
#include "Android/AndroidApplication.h"

#include <android_native_app_glue.h>
#endif

#include "PixoLauncherSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FLauncherDownloadStarted, const FString&, Name, int, Size);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherDownloadCompleted, const FString&, Name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherDownloadCanceled, const FString&, Name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherDownloadFailed, const FString&, Name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FLauncherDownloadProgressed, const FString&, Name, float, ProgressPercentage);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherExtractionStarted, const FString&, Name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherExtractionCompleted, const FString&, Name);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FLauncherInstallReady, const FString&, PackageName, int, Size);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherInstallationStarted, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherInstallationCompleted, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherInstallationCanceled, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherInstallationFailed, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FLauncherInstallationProgressed, const FString&, PackageName, float, ProgressPercentage);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherUninstallationStarted, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherUninstallationCompleted, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherUninstallationCanceled, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLauncherUninstallationFailed, const FString&, PackageName);

/**
	\class UPixoLauncherSubsystem
	\brief A subsystem that contains functions to download, install and launch applications.

	UPixoLauncherSubsystem contains functionality to download, install and launch applications.

	\todo Create an interface class for each platform we want to use and establish a platform
		specific version of that class to call against.
 */
UCLASS(BlueprintType, Blueprintable, DisplayName = "PixoVR Launcher")
class UPixoLauncherSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:
	UPixoLauncherSubsystem();

	void Initialize(FSubsystemCollectionBase& Collection);

	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool IsApplicationInstalled(const FString& ApplicationName);
	
	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool LaunchApplication(const FString& ApplicationName, const FString& ExtraKey, const FString& ExtraValue);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	void LaunchURL(const FString& URL);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	FString GetApplicationExtra(const FString& ExtraKey);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool InstallApplication(const FString& Url);


#if PLATFORM_ANDROID
	jclass PlatformClassID;
	jmethodID LaunchApplicationFunction;
	jmethodID IsApplicationInstalledFunction;
	jmethodID GetApplicationExtraFunction;
	jmethodID InstallApplicationFunction;
	jmethodID LaunchURLFunction;
#endif

	// Used for going from Android to Unreal, C++ only.
	static UPixoLauncherSubsystem* GetInstance();

private:

	static UPixoLauncherSubsystem* SubsystemInstance;

public:

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherDownloadStarted OnDownloadStarted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherDownloadCompleted OnDownloadCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherDownloadCanceled OnDownloadCanceled;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherDownloadFailed OnDownloadFailed;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherDownloadProgressed OnDownloadProgressed;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherExtractionStarted OnExtractionStarted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherExtractionCompleted OnExtractionCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherInstallReady OnInstallReady;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherInstallationStarted OnInstallationStarted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherInstallationCompleted OnInstallationCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherInstallationCanceled OnInstallationCanceled;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherInstallationFailed OnInstallationFailed;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherInstallationProgressed OnInstallationProgressed;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherUninstallationStarted OnUninstallationStarted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherUninstallationCompleted OnUninstallationCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherUninstallationCanceled OnUninstallationCanceled;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FLauncherUninstallationFailed OnUninstallationFailed;
};
