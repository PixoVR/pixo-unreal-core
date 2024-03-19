// Copyright 2024 PixoVR Corp. All Rights Reserved.


#include "PixoDownloadManagerSubsystem.h"
#include "PixoLauncherSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogPixoDownloadManagerSubsystem, Log, All);

#define Log(pmt, ...)	UE_LOG(LogPixoDownloadManagerSubsystem, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...)	UE_LOG(LogPixoDownloadManagerSubsystem, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoDownloadManagerSubsystem, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoDownloadManagerSubsystem, Fatal, TEXT(pmt), ##__VA_ARGS__)

UPixoDownloadManagerSubsystem::UPixoDownloadManagerSubsystem()
	: UGameInstanceSubsystem()
{

}

void UPixoDownloadManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	UPixoLauncherSubsystem* LauncherSubsystem = UPixoLauncherSubsystem::GetInstance();

	LauncherSubsystem->OnStaticDownloadStarted.AddLambda([&](const FString& PackageName, int Size) -> void { OnDownloadStarted(PackageName); });
	LauncherSubsystem->OnStaticExtractionStarted.AddLambda([&](const FString& PackageName) -> void { OnExtractionStarted(PackageName); });
	LauncherSubsystem->OnStaticInstallationStarted.AddLambda([&](const FString& PackageName) -> void { OnInstallStarted(PackageName); });
	LauncherSubsystem->OnStaticInstallationCompleted.AddLambda([&](const FString& PackageName) -> void { OnInstallStopped(PackageName); });
}

void UPixoDownloadManagerSubsystem::Deinitialize()
{
	
}

//COREUOBJECT_API virtual void PostLoad();

bool UPixoDownloadManagerSubsystem::StartInstallation(const FString& DisplayName, const FString& PackageName, const FString& URL)
{
	if (ActiveInstalls.Find(PackageName))
		return false;

	FDownloadPackageData NewInstall;
	NewInstall.DisplayName = DisplayName;
	NewInstall.PackageName = PackageName;
	NewInstall.Progress = 0.0f;
	NewInstall.State = EInstallState::Undefined;

	ActiveInstalls.Add(PackageName, NewInstall);

	bool bCouldInstall = UPixoLauncherSubsystem::GetInstance()->InstallApplication(URL);

	if (bCouldInstall)
	{
		OnInstallUpdate.Broadcast(PackageName, DisplayName, EInstallState::Undefined, 0.0f);
	}

	return bCouldInstall;
}

bool UPixoDownloadManagerSubsystem::StartUninstallation(const FString& DisplayName, const FString& PackageName)
{
	if (!UPixoLauncherSubsystem::GetInstance()->IsApplicationInstalled(PackageName))
	{
		return false;
	}

	if (ActiveInstalls.Find(PackageName))
	{
		return false;
	}

	FDownloadPackageData NewInstall;
	NewInstall.DisplayName = DisplayName;
	NewInstall.PackageName = PackageName;
	NewInstall.Progress = 0.0f;
	NewInstall.State = EInstallState::Undefined;

	ActiveInstalls.Add(PackageName, NewInstall);

	// Implement once we have uninstall working.
	return false;
	//return UPixoLauncherSubsystem::GetInstance()->UninstallApplication(URL);
}

void UPixoDownloadManagerSubsystem::OnDownloadStarted(const FString& PackageName)
{
	ActiveInstalls[PackageName].State = EInstallState::Downloading;
	ActiveInstalls[PackageName].Progress = 0.0f;
}

void UPixoDownloadManagerSubsystem::OnDownloadProgress(const FString& PackageName, float Progress)
{
	ActiveInstalls[PackageName].Progress = Progress;
}

void UPixoDownloadManagerSubsystem::OnDownloadStopped(const FString& PackageName)
{
	ActiveInstalls.Remove(PackageName);
}

void UPixoDownloadManagerSubsystem::OnExtractionStarted(const FString& PackageName)
{
	ActiveInstalls[PackageName].State = EInstallState::Extracting;
	ActiveInstalls[PackageName].Progress = 0.0f;
}

void UPixoDownloadManagerSubsystem::OnExtractionProgress(const FString& PackageName, float Progress)
{
	ActiveInstalls[PackageName].Progress = Progress;
}

void UPixoDownloadManagerSubsystem::OnExtractionStopped(const FString& PackageName)
{
	ActiveInstalls.Remove(PackageName);
}

void UPixoDownloadManagerSubsystem::OnInstallStarted(const FString& PackageName)
{
	ActiveInstalls[PackageName].State = EInstallState::Installing;
	ActiveInstalls[PackageName].Progress = 0.0f;
}

void UPixoDownloadManagerSubsystem::OnInstallProgress(const FString& PackageName, float Progress)
{
	ActiveInstalls[PackageName].Progress = Progress;
}

void UPixoDownloadManagerSubsystem::OnInstallStopped(const FString& PackageName)
{
	ActiveInstalls.Remove(PackageName);
}

void UPixoDownloadManagerSubsystem::OnUninstallStarted(const FString& PackageName)
{
	ActiveInstalls[PackageName].State = EInstallState::Uninstalling;
	ActiveInstalls[PackageName].Progress = 0.0f;
}

void UPixoDownloadManagerSubsystem::OnUninstallProgress(const FString& PackageName, float Progress)
{
	ActiveInstalls[PackageName].Progress = Progress;
}

void UPixoDownloadManagerSubsystem::OnUninstallStopped(const FString& PackageName)
{
	ActiveInstalls.Remove(PackageName);
}

#undef Fatal
#undef Error
#undef Warn
#undef Log