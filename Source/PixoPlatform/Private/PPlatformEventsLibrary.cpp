// Copyright Epic Games, Inc. All Rights Reserved.

#include "PPlatformEventsLibrary.h"
#include "PixoPlatform.h"
#include "PPlatformSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogPixoPlatformEventsLibrary, Log, All);

#define Log(pmt, ...) UE_LOG(LogPixoPlatformEventsLibrary, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPixoPlatformEventsLibrary, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoPlatformEventsLibrary, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoPlatformEventsLibrary, Fatal, TEXT(pmt), ##__VA_ARGS__)

UPPlatformEventsLibrary::UPPlatformEventsLibrary(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
{

}

void UPPlatformEventsLibrary::DownloadStarted(const FString& Name, int DownloadSize)
{
    UPPlatformSubsystem::GetInstance()->OnDownloadStarted.Broadcast(Name, DownloadSize);
}

void UPPlatformEventsLibrary::DownloadCompleted(const FString& Name)
{
    UPPlatformSubsystem::GetInstance()->OnDownloadCompleted.Broadcast(Name);
}

void UPPlatformEventsLibrary::DownloadCanceled(const FString& Name)
{
    UPPlatformSubsystem::GetInstance()->OnDownloadCanceled.Broadcast(Name);
}

void UPPlatformEventsLibrary::DownloadFailed(const FString& Name)
{
    UPPlatformSubsystem::GetInstance()->OnDownloadFailed.Broadcast(Name);
}

void UPPlatformEventsLibrary::DownloadProgressed(const FString& Name, float ProgressPercentage)
{
    UPPlatformSubsystem::GetInstance()->OnDownloadProgressed.Broadcast(Name, ProgressPercentage);
}

void UPPlatformEventsLibrary::ExtractionStarted(const FString& Name)
{
    UPPlatformSubsystem::GetInstance()->OnExtractionStarted.Broadcast(Name);
}

void UPPlatformEventsLibrary::ExtractionCompleted(const FString& Name)
{
    UPPlatformSubsystem::GetInstance()->OnExtractionCompleted.Broadcast(Name);
}

void UPPlatformEventsLibrary::InstallReady(FString PackageName, long InstallSize)
{
    UPPlatformSubsystem::GetInstance()->OnInstallReady.Broadcast(PackageName, InstallSize);
}

void UPPlatformEventsLibrary::InstallationStarted(FString PackageName)
{
    UPPlatformSubsystem::GetInstance()->OnInstallationStarted.Broadcast(PackageName);
}

void UPPlatformEventsLibrary::InstallationCompleted(FString PackageName)
{
    UPPlatformSubsystem::GetInstance()->OnInstallationCompleted.Broadcast(PackageName);
}

void UPPlatformEventsLibrary::InstallationCanceled(FString PackageName)
{
    UPPlatformSubsystem::GetInstance()->OnInstallationCanceled.Broadcast(PackageName);
}

void UPPlatformEventsLibrary::InstallationFailed(FString PackageName)
{
    UPPlatformSubsystem::GetInstance()->OnInstallationFailed.Broadcast(PackageName);
}

void UPPlatformEventsLibrary::InstallationProgressed(FString PackageName, float ProgressPercentage)
{
    UPPlatformSubsystem::GetInstance()->OnInstallationProgressed.Broadcast(PackageName, ProgressPercentage);
}

void UPPlatformEventsLibrary::UninstallationStarted(FString PackageName)
{
    UPPlatformSubsystem::GetInstance()->OnUninstallationStarted.Broadcast(PackageName);
}

void UPPlatformEventsLibrary::UninstallationCompleted(FString PackageName)
{
    UPPlatformSubsystem::GetInstance()->OnUninstallationCompleted.Broadcast(PackageName);
}

void UPPlatformEventsLibrary::UninstallationCanceled(FString PackageName)
{
    UPPlatformSubsystem::GetInstance()->OnUninstallationCanceled.Broadcast(PackageName);
}

void UPPlatformEventsLibrary::UninstallationFailed(FString PackageName)
{
    UPPlatformSubsystem::GetInstance()->OnUninstallationFailed.Broadcast(PackageName);
}

#undef Fatal
#undef Error
#undef Warn
#undef Log