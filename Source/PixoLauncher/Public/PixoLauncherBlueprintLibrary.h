#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "PixoLauncherBlueprintLibrary.generated.h"

class USaveGame;

UCLASS()
class UPixoLauncherBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_UCLASS_BODY()

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Save Game To HMD Safe Slot", Keywords = "PixoPlatform save game HMD"), Category = "Pixo Platform|HMD")
	static bool SaveGameToSlot(USaveGame* SaveGameObject, const FString& SlotName, const int32 UserIndex);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Load Game From HMD Safe Slot", Keywords = "PixoPlatform load game HMD"), Category = "Pixo Platform|HMD")
	static USaveGame* LoadGameFromSlot(const FString& SlotName, const int32 UserIndex);

	static bool SaveDataToSlot(const TArray<uint8>& InSaveData, const FString& SlotName, const int32 UserIndex);

	static bool LoadDataFromSlot(TArray<uint8>& OutSaveData, const FString& SlotName, const int32 UserIndex);

public: // C++ Only, used as middle man to get from Java to Unreal

	static void DownloadStarted(const FString& Name, int DownloadSize);

	static void DownloadCompleted(const FString& Name);

	static void DownloadCanceled(const FString& Name);

	static void DownloadFailed(const FString& Name);

	static void DownloadProgressed(const FString& Name, float ProgressPercentage);

	static void ExtractionStarted(const FString& Name);

	static void ExtractionCompleted(const FString& Name);

	static void ExtractionProgressed(const FString& Name, float ProgressPercentage);

	static void InstallReady(FString PackageName, long InstallSize);

	static void InstallationStarted(FString PackageName);

	static void InstallationCompleted(FString PackageName);

	static void InstallationCanceled(FString PackageName);

	static void InstallationFailed(FString PackageName);

	static void InstallationProgressed(FString PackageName, float ProgressPercentage);

	static void UninstallationStarted(FString PackageName);

	static void UninstallationCompleted(FString PackageName);

	static void UninstallationCanceled(FString PackageName);

	static void UninstallationFailed(FString PackageName);
};
