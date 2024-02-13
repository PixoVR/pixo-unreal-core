// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"

#if PLATFORM_ANDROID
#include "Android/AndroidJNI.h"
#include "Android/AndroidApplication.h"

#include <android_native_app_glue.h>
#endif

#include "PPlatformSubsystem.generated.h"

class IPPlatformUtilitiesInterface;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDownloadStarted, const FString&, Name, int, Size);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDownloadCompleted, const FString&, Name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDownloadCanceled, const FString&, Name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDownloadFailed, const FString&, Name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDownloadProgressed, const FString&, Name, float, ProgressPercentage);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FExtractionStarted, const FString&, Name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FExtractionCompleted, const FString&, Name);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FInstallReady, const FString&, PackageName, int, Size);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInstallationStarted, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInstallationCompleted, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInstallationCanceled, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInstallationFailed, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FInstallationProgressed, const FString&, PackageName, float, ProgressPercentage);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUninstallationStarted, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUninstallationCompleted, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUninstallationCanceled, const FString&, PackageName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUninstallationFailed, const FString&, PackageName);

/**
	\class UPPlatformSubsystem
	\brief A subsystem that contains functions to download, install and launch applications.

	UPPlatformSubsystem contains functionality to download, install and launch applications.

	\todo Create an interface class for each platform we want to use and establish a platform
		specific version of that class to call against.
 */
UCLASS(BlueprintType, Blueprintable)
class UPPlatformSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UPPlatformSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "Pixo Platform")
	bool IsApplicationInstalled(const FString& ApplicationName);
	
	UFUNCTION(BlueprintCallable, Category = "Pixo Platform")
	bool LaunchApplication(const FString& ApplicationName, const FString& ExtraKey, const FString& ExtraValue);

	UFUNCTION(BlueprintCallable, Category = "Pixo Platform")
	bool InstallApplication(const FString& Url);

	UFUNCTION(BlueprintCallable, Category = "Pixo Platform")
	void LogToJava(const FString& Message);

	// C++ bound, because trying to pass a UWorld or hoping that GEngine can get you that world is a lot more effort.
	static UPPlatformSubsystem* GetInstance();

private:

	IPPlatformUtilitiesInterface* PlatformUtilityLibrary;
	
	static UPPlatformSubsystem* SubsystemInstance;

public:
	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FDownloadStarted OnDownloadStarted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FDownloadCompleted OnDownloadCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FDownloadCanceled OnDownloadCanceled;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FDownloadFailed OnDownloadFailed;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FDownloadProgressed OnDownloadProgressed;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FExtractionStarted OnExtractionStarted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FExtractionCompleted OnExtractionCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FInstallReady OnInstallReady;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FInstallationStarted OnInstallationStarted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FInstallationCompleted OnInstallationCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FInstallationCanceled OnInstallationCanceled;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FInstallationFailed OnInstallationFailed;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FInstallationProgressed OnInstallationProgressed;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FUninstallationStarted OnUninstallationStarted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FUninstallationCompleted OnUninstallationCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FUninstallationCanceled OnUninstallationCanceled;

	UPROPERTY(BlueprintAssignable, Category = "Pixo Platform|Event")
	FUninstallationFailed OnUninstallationFailed;
};
