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

	UFUNCTION(BlueprintCallable)
	static void DownloadStarted(const FString& Name, int DownloadSize);

	UFUNCTION(BlueprintCallable)
	static void DownloadCompleted(const FString& Name);

	UFUNCTION(BlueprintCallable)
	static void DownloadCanceled(const FString& Name);

	UFUNCTION(BlueprintCallable)
	static void DownloadFailed(const FString& Name);

	UFUNCTION(BlueprintCallable)
	static void DownloadProgressed(const FString& Name, float ProgressPercentage);

	UFUNCTION(BlueprintCallable)
	static void ExtractionStarted(const FString& Name);

	UFUNCTION(BlueprintCallable)
	static void ExtractionCompleted(const FString& Name);

	UFUNCTION(BlueprintCallable)
	static void ExtractionProgressed(const FString& Name, float ProgressPercentage);

	static void InstallReady(FString PackageName, long InstallSize);

	UFUNCTION(BlueprintCallable)
	static void InstallationStarted(FString PackageName);

	UFUNCTION(BlueprintCallable)
	static void InstallationCompleted(FString PackageName);

	UFUNCTION(BlueprintCallable)
	static void InstallationCanceled(FString PackageName);

	UFUNCTION(BlueprintCallable)
	static void InstallationFailed(FString PackageName);

	UFUNCTION(BlueprintCallable)
	static void InstallationProgressed(FString PackageName, float ProgressPercentage);

	UFUNCTION(BlueprintCallable)
	static void UninstallationStarted(FString PackageName);

	UFUNCTION(BlueprintCallable)
	static void UninstallationCompleted(FString PackageName);

	UFUNCTION(BlueprintCallable)
	static void UninstallationCanceled(FString PackageName);

	UFUNCTION(BlueprintCallable)
	static void UninstallationFailed(FString PackageName);
};
