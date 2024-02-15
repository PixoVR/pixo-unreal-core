#include "PixoLauncherBlueprintLibrary.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/SaveGame.h"
#include "PixoLauncherSaveGameSystem.h"
#include "PixoLauncherSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogPixoPlatformHMDLibrary, Log, All);

#define Log(pmt, ...) UE_LOG(LogPixoPlatformHMDLibrary, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPixoPlatformHMDLibrary, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoPlatformHMDLibrary, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoPlatformHMDLibrary, Fatal, TEXT(pmt), ##__VA_ARGS__)

static FPixoLauncherSaveGameSystem PlatformSaveGameSystem;

UPixoLauncherBlueprintLibrary::UPixoLauncherBlueprintLibrary(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{

}

bool UPixoLauncherBlueprintLibrary::SaveGameToSlot(USaveGame* SaveGameObject, const FString& SlotName, const int32 UserIndex)
{
	// This is a wrapper around the functions reading to/from a byte array
	TArray<uint8> ObjectBytes;
	if (UGameplayStatics::SaveGameToMemory(SaveGameObject, ObjectBytes))
	{
		return SaveDataToSlot(ObjectBytes, SlotName, UserIndex);
	}
	return false;
}

USaveGame* UPixoLauncherBlueprintLibrary::LoadGameFromSlot(const FString& SlotName, const int32 UserIndex)
{
	// This is a wrapper around the functions reading to/from a byte array
	TArray<uint8> ObjectBytes;
	if (LoadDataFromSlot(ObjectBytes, SlotName, UserIndex))
	{
		return UGameplayStatics::LoadGameFromMemory(ObjectBytes);
	}

	return nullptr;
}

bool UPixoLauncherBlueprintLibrary::SaveDataToSlot(const TArray<uint8>& InSaveData, const FString& SlotName, const int32 UserIndex)
{
	if (InSaveData.Num() > 0 && SlotName.Len() > 0)
	{
		// Stuff that data into the save system with the desired file name
		return PlatformSaveGameSystem.SaveGame(false, *SlotName, UserIndex, InSaveData);
	}

	return false;
}

bool UPixoLauncherBlueprintLibrary::LoadDataFromSlot(TArray<uint8>& OutSaveData, const FString& SlotName, const int32 UserIndex)
{
	// If we have a save system and a valid name..
	if (SlotName.Len() > 0)
	{
		if (PlatformSaveGameSystem.LoadGame(false, *SlotName, UserIndex, OutSaveData))
		{
			return true;
		}
	}

	// Clear buffer on a failed read
	OutSaveData.Reset();
	return false;
}

void UPixoLauncherBlueprintLibrary::DownloadStarted(const FString& Name, int DownloadSize)
{
	UPixoLauncherSubsystem::GetInstance()->OnDownloadStarted.Broadcast(Name, DownloadSize);
}

void UPixoLauncherBlueprintLibrary::DownloadCompleted(const FString& Name)
{
	UPixoLauncherSubsystem::GetInstance()->OnDownloadCompleted.Broadcast(Name);
}

void UPixoLauncherBlueprintLibrary::DownloadCanceled(const FString& Name)
{
	UPixoLauncherSubsystem::GetInstance()->OnDownloadCanceled.Broadcast(Name);
}

void UPixoLauncherBlueprintLibrary::DownloadFailed(const FString& Name)
{
	UPixoLauncherSubsystem::GetInstance()->OnDownloadFailed.Broadcast(Name);
}

void UPixoLauncherBlueprintLibrary::DownloadProgressed(const FString& Name, float ProgressPercentage)
{
	UPixoLauncherSubsystem::GetInstance()->OnDownloadProgressed.Broadcast(Name, ProgressPercentage);
}

void UPixoLauncherBlueprintLibrary::ExtractionStarted(const FString& Name)
{
	UPixoLauncherSubsystem::GetInstance()->OnExtractionStarted.Broadcast(Name);
}

void UPixoLauncherBlueprintLibrary::ExtractionCompleted(const FString& Name)
{
	UPixoLauncherSubsystem::GetInstance()->OnExtractionCompleted.Broadcast(Name);
}

void UPixoLauncherBlueprintLibrary::InstallReady(FString PackageName, long InstallSize)
{
	UPixoLauncherSubsystem::GetInstance()->OnInstallReady.Broadcast(PackageName, InstallSize);
}

void UPixoLauncherBlueprintLibrary::InstallationStarted(FString PackageName)
{
	UPixoLauncherSubsystem::GetInstance()->OnInstallationStarted.Broadcast(PackageName);
}

void UPixoLauncherBlueprintLibrary::InstallationCompleted(FString PackageName)
{
	UPixoLauncherSubsystem::GetInstance()->OnInstallationCompleted.Broadcast(PackageName);
}

void UPixoLauncherBlueprintLibrary::InstallationCanceled(FString PackageName)
{
	UPixoLauncherSubsystem::GetInstance()->OnInstallationCanceled.Broadcast(PackageName);
}

void UPixoLauncherBlueprintLibrary::InstallationFailed(FString PackageName)
{
	UPixoLauncherSubsystem::GetInstance()->OnInstallationFailed.Broadcast(PackageName);
}

void UPixoLauncherBlueprintLibrary::InstallationProgressed(FString PackageName, float ProgressPercentage)
{
	UPixoLauncherSubsystem::GetInstance()->OnInstallationProgressed.Broadcast(PackageName, ProgressPercentage);
}

void UPixoLauncherBlueprintLibrary::UninstallationStarted(FString PackageName)
{
	UPixoLauncherSubsystem::GetInstance()->OnUninstallationStarted.Broadcast(PackageName);
}

void UPixoLauncherBlueprintLibrary::UninstallationCompleted(FString PackageName)
{
	UPixoLauncherSubsystem::GetInstance()->OnUninstallationCompleted.Broadcast(PackageName);
}

void UPixoLauncherBlueprintLibrary::UninstallationCanceled(FString PackageName)
{
	UPixoLauncherSubsystem::GetInstance()->OnUninstallationCanceled.Broadcast(PackageName);
}

void UPixoLauncherBlueprintLibrary::UninstallationFailed(FString PackageName)
{
	UPixoLauncherSubsystem::GetInstance()->OnUninstallationFailed.Broadcast(PackageName);
}

#undef Fatal
#undef Error
#undef Warn
#undef Log