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
	LauncherSubsystem->OnStaticDownloadProgressed.AddLambda([&](const FString& PackageName, float Progress) -> void { OnDownloadProgress(PackageName, Progress); });
	LauncherSubsystem->OnStaticDownloadCanceled.AddLambda([&](const FString& PackageName) -> void { OnDownloadStopped(PackageName); });
	LauncherSubsystem->OnStaticDownloadFailed.AddLambda([&](const FString& PackageName) -> void { OnDownloadStopped(PackageName); });
	
	LauncherSubsystem->OnStaticExtractionStarted.AddLambda([&](const FString& PackageName) -> void { OnExtractionStarted(PackageName); });
	LauncherSubsystem->OnStaticExtractionProgressed.AddLambda([&](const FString& PackageName, float Progress) -> void { OnExtractionProgress(PackageName, Progress); });

	LauncherSubsystem->OnStaticInstallationStarted.AddLambda([&](const FString& PackageName) -> void { OnInstallStarted(PackageName); });
	LauncherSubsystem->OnStaticInstallationCompleted.AddLambda([&](const FString& PackageName) -> void { OnInstallCompleted(PackageName); });
	LauncherSubsystem->OnStaticInstallationCanceled.AddLambda([&](const FString& PackageName) -> void { OnInstallStopped(PackageName); });
	LauncherSubsystem->OnStaticInstallationFailed.AddLambda([&](const FString& PackageName) -> void { OnInstallStopped(PackageName); });

	LauncherSubsystem->OnStaticUninstallationStarted.AddLambda([&](const FString& PackageName) -> void { OnUninstallStarted(PackageName); });
	LauncherSubsystem->OnStaticUninstallationCompleted.AddLambda([&](const FString& PackageName) -> void { OnUninstallCompleted(PackageName); });
	LauncherSubsystem->OnStaticUninstallationCanceled.AddLambda([&](const FString& PackageName) -> void { OnUninstallStopped(PackageName); });
	LauncherSubsystem->OnStaticUninstallationFailed.AddLambda([&](const FString& PackageName) -> void { OnUninstallStopped(PackageName); });
}

void UPixoDownloadManagerSubsystem::Deinitialize()
{
	
}

bool UPixoDownloadManagerSubsystem::StartInstallation(UObject* WorldContextObject, const FString& DisplayName, const FString& PackageName, const FString& URL)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
		return false;

	FDownloadPackageData NewInstall;
	NewInstall.DisplayName = DisplayName;
	NewInstall.PackageName = PackageName;
	NewInstall.Progress = 0.0f;
	NewInstall.State = EInstallState::Waiting;

	ActiveInstalls.Add(Key, NewInstall);

	bool bCouldInstall = UPixoLauncherSubsystem::GetInstance()->InstallApplication(WorldContextObject, PackageName, URL);

	if (bCouldInstall)
	{
		OnInstallUpdate.Broadcast(PackageName, DisplayName, EInstallState::Waiting, 0.0f);
	}

	return bCouldInstall;
}

bool UPixoDownloadManagerSubsystem::StartUninstallation(UObject* WorldContextObject, const FString& DisplayName, const FString& PackageName)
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
	NewInstall.State = EInstallState::Waiting;

	ActiveInstalls.Add(PackageName, NewInstall);

	// Implement once we have uninstall working.
	return UPixoLauncherSubsystem::GetInstance()->UninstallApplication(WorldContextObject, PackageName);
}

void UPixoDownloadManagerSubsystem::OnDownloadStarted(const FString& PackageName)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, TEXT("Download started."));

	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		ActiveInstalls[Key].State = EInstallState::Downloading;
		ActiveInstalls[Key].Progress = 0.0f;
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, ActiveInstalls[Key].State, 0.0f);
	}
}

void UPixoDownloadManagerSubsystem::OnDownloadProgress(const FString& PackageName, float Progress)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		ActiveInstalls[Key].State = EInstallState::Downloading;
		ActiveInstalls[Key].Progress = Progress;
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, ActiveInstalls[Key].State, Progress);
	}
}

void UPixoDownloadManagerSubsystem::OnDownloadStopped(const FString& PackageName)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, EInstallState::Canceled, 1.0f);
		ActiveInstalls.Remove(Key);
	}
}

void UPixoDownloadManagerSubsystem::OnExtractionStarted(const FString& PackageName)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Extraction started."));

	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		ActiveInstalls[Key].State = EInstallState::Extracting;
		ActiveInstalls[Key].Progress = 0.0f;
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, ActiveInstalls[Key].State, 0.0f);
	}
}

void UPixoDownloadManagerSubsystem::OnExtractionProgress(const FString& PackageName, float Progress)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		ActiveInstalls[Key].Progress = Progress;
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, ActiveInstalls[Key].State, Progress);
	}
}

void UPixoDownloadManagerSubsystem::OnExtractionStopped(const FString& PackageName)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Extraction stopped."));

	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, EInstallState::Canceled, 100.0f);
		ActiveInstalls.Remove(Key);
	}
}

void UPixoDownloadManagerSubsystem::OnInstallStarted(const FString& PackageName)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Install started."));

	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		ActiveInstalls[Key].State = EInstallState::Installing;
		ActiveInstalls[Key].Progress = 0.0f;
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, ActiveInstalls[Key].State, 0.0f);
	}
}

void UPixoDownloadManagerSubsystem::OnInstallProgress(const FString& PackageName, float Progress)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		ActiveInstalls[Key].Progress = Progress;
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, ActiveInstalls[Key].State, Progress);
	}
}

void UPixoDownloadManagerSubsystem::OnInstallStopped(const FString& PackageName)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Install stopped."));

	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, EInstallState::Canceled, 100.0f);
		ActiveInstalls.Remove(Key);
	}
}

void UPixoDownloadManagerSubsystem::OnInstallCompleted(const FString& PackageName)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Install completed."));

	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, EInstallState::Completed, 100.0f);
		ActiveInstalls.Remove(Key);
	}
}

void UPixoDownloadManagerSubsystem::OnUninstallStarted(const FString& PackageName)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		ActiveInstalls[Key].State = EInstallState::Uninstalling;
		ActiveInstalls[Key].Progress = 0.0f;
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, ActiveInstalls[Key].State, 0.0f);
	}
}

void UPixoDownloadManagerSubsystem::OnUninstallProgress(const FString& PackageName, float Progress)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		ActiveInstalls[Key].Progress = Progress;
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, ActiveInstalls[Key].State, Progress);
	}
}

void UPixoDownloadManagerSubsystem::OnUninstallStopped(const FString& PackageName)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, EInstallState::Canceled, 100.0f);
		ActiveInstalls.Remove(Key);
	}
}

void UPixoDownloadManagerSubsystem::OnUninstallCompleted(const FString& PackageName)
{
	FString Key = PackageName.ToLower();
	if (ActiveInstalls.Find(Key))
	{
		OnInstallUpdate.Broadcast(ActiveInstalls[Key].PackageName, ActiveInstalls[Key].DisplayName, EInstallState::Completed, 100.0f);
		ActiveInstalls.Remove(Key);
	}
}

#undef Fatal
#undef Error
#undef Warn
#undef Log