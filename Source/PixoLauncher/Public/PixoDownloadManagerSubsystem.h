// Copyright 2024 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "PixoDownloadManagerSubsystem.generated.h"


UENUM(BlueprintType)
enum class EInstallState : uint8
{
	Waiting UMETA(DisplayName = "Waiting"),
	Downloading,
	Extracting,
	Installing,
	Uninstalling,
	Completed,
	Canceled,
};

USTRUCT(BlueprintType)
struct FDownloadPackageData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FString PackageName;

	UPROPERTY(BlueprintReadWrite)
	FString DisplayName;

	UPROPERTY(BlueprintReadWrite)
	EInstallState State = EInstallState::Waiting;

	UPROPERTY(BlueprintReadWrite)
	float Progress = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FDownloadManagerInstallUpdate, const FString&, Name, const FString&, DisplayName, EInstallState, State, float, Progress);

/**
	\class UPixoDownloadManagerSubsystem
	\brief A subsystem that tracks what active downloads and installs are running.
 */
UCLASS(BlueprintType, Blueprintable, DisplayName = "PixoVR Download Manager")
class UPixoDownloadManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPixoDownloadManagerSubsystem();

	void Initialize(FSubsystemCollectionBase& Collection);

	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Download Manager", meta = (WorldContext = "WorldContextObject"))
	bool StartInstallation(UObject* WorldContextObject, const FString& DisplayName, const FString& PackageName, const FString& URL);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Download Manager", meta = (WorldContext = "WorldContextObject"))
	bool StartUninstallation(UObject* WorldContextObject, const FString& DisplayName, const FString& PackageName);

public:
	
	UPROPERTY(BlueprintAssignable, Category = "Download Manager|Event")
	FDownloadManagerInstallUpdate OnInstallUpdate;

protected:

	UPROPERTY(BlueprintReadOnly)
	TMap<FString, FDownloadPackageData> ActiveInstalls;

protected:

	void OnDownloadStarted(const FString& PackageName);
	void OnDownloadProgress(const FString& PackageName, float Progress);
	void OnDownloadStopped(const FString& PackageName);
	
	void OnExtractionStarted(const FString& PackageName);
	void OnExtractionProgress(const FString& PackageName, float Progress);
	void OnExtractionStopped(const FString& PackageName);
	
	void OnInstallStarted(const FString& PackageName);
	void OnInstallProgress(const FString& PackageName, float Progress);
	void OnInstallStopped(const FString& PackageName);
	void OnInstallCompleted(const FString& PackageName);

	void OnUninstallStarted(const FString& PackageName);
	void OnUninstallProgress(const FString& PackageName, float Progress);
	void OnUninstallStopped(const FString& PackageName);
	void OnUninstallCompleted(const FString& PackageName);
};
