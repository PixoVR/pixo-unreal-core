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

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FLauncherMockerSpawned, AActor*, MockDownloadActor, const FString&, ApkName, const FString&, Url);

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

// Static multicast
DECLARE_MULTICAST_DELEGATE_TwoParams(FStaticLauncherDownloadStarted, const FString&, int);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherDownloadCompleted, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherDownloadCanceled, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherDownloadFailed, const FString&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FStaticLauncherDownloadProgressed, const FString&, float);

DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherExtractionStarted, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherExtractionCompleted, const FString&);

DECLARE_MULTICAST_DELEGATE_TwoParams(FStaticLauncherInstallReady, const FString&, int);

DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherInstallationStarted, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherInstallationCompleted, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherInstallationCanceled, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherInstallationFailed, const FString&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FStaticLauncherInstallationProgressed, const FString&, float);

DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherUninstallationStarted, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherUninstallationCompleted, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherUninstallationCanceled, const FString&);
DECLARE_MULTICAST_DELEGATE_OneParam(FStaticLauncherUninstallationFailed, const FString&);

/**
	\class UPixoLauncherSubsystem
	\brief A subsystem that contains functions to download, install and launch applications.

	UPixoLauncherSubsystem contains functionality to download, install and launch applications.

	\todo Create an interface class for each platform we want to use and establish a platform
		specific version of that class to call against.
 */
UCLASS(BlueprintType, Blueprintable, DisplayName = "PixoVR Launcher")
class PIXOLAUNCHER_API UPixoLauncherSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:
	UPixoLauncherSubsystem();

	void Initialize(FSubsystemCollectionBase& Collection);

	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher|Debug")
	void OutputAllInstalledPackages();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	void AndroidLog(const FString& Log);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool IsApplicationInstalled(const FString& ApplicationName);
	
	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool LaunchApplication(const FString& ApplicationName, const TArray<FString>& ExtraKey, const TArray<FString>& ExtraValue);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	void LaunchURL(const FString& URL);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	FString GetIntentData();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	FString GetApplicationExtra(const FString& ExtraKey);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "PixoVR|Launcher")
	FString GetApplicationVersionName(const FString& ApplicationName);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher", meta = (WorldContext = "WorldContextObject"))
	bool InstallApplication(UObject* WorldContextObject, const FString& ApkName, const FString& Url);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool UninstallApplication(UObject* WorldContextObject, const FString& ApkName);

	UFUNCTION(BlueprintPure, Category = "PixoVR|Launcher|Debug")
	bool UsesMocker();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool DoesSharedFileExist(const FString& FileName);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	FString WriteSharedFile(const FString& FileName, const FString& FileContent);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	FString ReadSharedFile(const FString& FileName);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool DeleteSharedFileExist(const FString& FileName);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher|Debug")
	void SetMockDownloader(UClass* MockClass);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	FString GetDeviceSerialNumber();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Launcher")
	bool HasInstalledDeviceOwner();

#if PLATFORM_ANDROID
	jclass PlatformClassID;
	jmethodID LogAllPackagesFunction;
	jmethodID AndroidLogFunction;
	jmethodID LaunchApplicationFunction;
	jmethodID IsApplicationInstalledFunction;
	jmethodID GetIntentDataFunction;
	jmethodID GetApplicationExtraFunction;
	jmethodID InstallApplicationFunction;
	jmethodID UninstallApplicationFunction;
	jmethodID LaunchURLFunction;
	jmethodID GetApplicationVersionNameFunction;
	jmethodID DoesSharedFileExistsFunction;
	jmethodID WriteSharedFileFunction;
	jmethodID ReadSharedFileFunction;
	jmethodID DeleteSharedFileFunction;
	jmethodID GetDeviceSerialNumberFunction;
	jmethodID GetIsDeviceManagedByManageXRFunction;
#elif PLATFORM_WINDOWS
	UClass* MockDownloaderClass;
#endif

	// Used for going from Android to Unreal, C++ only.
	static UPixoLauncherSubsystem* GetInstance();

private:

	static UPixoLauncherSubsystem* SubsystemInstance;

public:

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherMockerSpawned OnMockerSpawned;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherDownloadStarted OnDownloadStarted;
	FStaticLauncherDownloadStarted OnStaticDownloadStarted;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherDownloadCompleted OnDownloadCompleted;
	FStaticLauncherDownloadCompleted OnStaticDownloadCompleted;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherDownloadCanceled OnDownloadCanceled;
	FStaticLauncherDownloadCanceled OnStaticDownloadCanceled;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherDownloadFailed OnDownloadFailed;
	FStaticLauncherDownloadFailed OnStaticDownloadFailed;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherDownloadProgressed OnDownloadProgressed;
	FStaticLauncherDownloadProgressed OnStaticDownloadProgressed;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherExtractionStarted OnExtractionStarted;
	FStaticLauncherExtractionStarted OnStaticExtractionStarted;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherExtractionCompleted OnExtractionCompleted;
	FStaticLauncherExtractionCompleted OnStaticExtractionCompleted;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherDownloadProgressed OnExtractionProgressed;
	FStaticLauncherDownloadProgressed OnStaticExtractionProgressed;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherInstallReady OnInstallReady;
	FStaticLauncherInstallReady OnStaticInstallReady;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherInstallationStarted OnInstallationStarted;
	FStaticLauncherInstallationStarted OnStaticInstallationStarted;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherInstallationCompleted OnInstallationCompleted;
	FStaticLauncherInstallationCompleted OnStaticInstallationCompleted;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherInstallationCanceled OnInstallationCanceled;
	FStaticLauncherInstallationCanceled OnStaticInstallationCanceled;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherInstallationFailed OnInstallationFailed;
	FStaticLauncherInstallationFailed OnStaticInstallationFailed;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherInstallationProgressed OnInstallationProgressed;
	FStaticLauncherInstallationProgressed OnStaticInstallationProgressed;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherUninstallationStarted OnUninstallationStarted;
	FStaticLauncherUninstallationStarted OnStaticUninstallationStarted;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherUninstallationCompleted OnUninstallationCompleted;
	FStaticLauncherUninstallationCompleted OnStaticUninstallationCompleted;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherUninstallationCanceled OnUninstallationCanceled;
	FStaticLauncherUninstallationCanceled OnStaticUninstallationCanceled;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Launcher|Event")
	FLauncherUninstallationFailed OnUninstallationFailed;
	FStaticLauncherUninstallationFailed OnStaticUninstallationFailed;
};
