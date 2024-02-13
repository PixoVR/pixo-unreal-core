// Copyright Epic Games, Inc. All Rights Reserved.

#include "PixoPlatformHMDLibrary.h"
#include "PixoPlatform.h"
#include "PPlatformSubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "GameFramework/SaveGame.h"
#include "PPlatformSaveGameSystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogPixoPlatformHMDLibrary, Log, All);

#define Log(pmt, ...) UE_LOG(LogPixoPlatformHMDLibrary, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPixoPlatformHMDLibrary, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoPlatformHMDLibrary, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoPlatformHMDLibrary, Fatal, TEXT(pmt), ##__VA_ARGS__)

static FPPlatformSaveGameSystem PlatformSaveGameSystem;

const TArray<FString> PicoNeo4Models =
{
	"A8E10",
	"A8E20",
	"A8E30",
	"A8E40",
	"A8E50",
	"A8110",
	"A8120",
	"A8130",
	"A8140",
	"A8150",
};

#ifdef PPLATFORM_TESTING
#define PicoNeo3 "Pico Neo 3"
#define ViveFocus3 "Vive Focus 3"

#if !PLATFORM_ANDROID
#define CurrentModel ViveFocus3
#endif
#else 
#define CurrentModel TEXT("")
#endif

UPixoPlatformHMDLibrary::UPixoPlatformHMDLibrary(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
{

}

FString UPixoPlatformHMDLibrary::GetHMDModel()
{
#if PLATFORM_ANDROID
	return FAndroidMisc::GetDeviceModel();
#else
	return CurrentModel;
#endif
}

TArray<FString> UPixoPlatformHMDLibrary::GetExpectedPlatformNames()
{
	TArray<FString> PlatformNames;

#if PLATFORM_ANDROID
	const FString DeviceName = UHeadMountedDisplayFunctionLibrary::GetHMDDeviceName().ToString();
#else
	const FString DeviceName = TEXT("WAVE:SUE");
#endif

#if PLATFORM_ANDROID
	const FString DeviceModel = FAndroidMisc::GetDeviceModel();
#else
	const FString DeviceModel = CurrentModel;
#endif

	Log("Getting platform for %s on device %s", *DeviceName, *DeviceModel);

	auto CheckExistingModels = [DeviceModel](const FString& InModel)
	{
		return InModel.Equals(DeviceModel, ESearchCase::IgnoreCase);
	};

	if (DeviceName.Equals("FPicoVRHMD") || DeviceName.Equals("PicoXRHMD") || DeviceName.Equals("PicoDP"))
	{
		if (PicoNeo4Models.ContainsByPredicate(CheckExistingModels))
		{
			PlatformNames = { "pico4" };
		}
		else if (DeviceModel.Equals("Pico Neo 3"))
		{
			PlatformNames = { "pico3" };
		}
		else if (DeviceModel.Equals("Pico Neo 2"))
		{
			PlatformNames = { "pico2" };
		}
	}
	else if (DeviceName.Equals("WaveVR") || DeviceName.Equals("WAVE:SUE"))
	{
		if (DeviceModel.Equals("VIVE Focus 3"))
		{
			PlatformNames = { "htcfocus3" };
		}
		else
		{
			PlatformNames = { "htcfocusplus" };
		}
	}
	else if (DeviceName.Equals("OculusHMD"))
	{
		PlatformNames = { "oculusquest", "oculusrift" };
	}
	else if (DeviceName.Equals("SteamVR"))
	{
		PlatformNames = { "htcvive", "windows" };
	}

	return PlatformNames;
}

bool UPixoPlatformHMDLibrary::IsCurrentPlatform(const FString& InExpectedPlatform)
{
	TArray<FString> ExpectedPlatforms = GetExpectedPlatformNames();
	if (ExpectedPlatforms.Contains(InExpectedPlatform))
		return true;

#if PLATFORM_ANDROID
	FString LogOutput = "Can't match " + InExpectedPlatform + " platform name to expected platforms.";
	UPPlatformSubsystem::GetInstance()->LogToJava(LogOutput);
#endif
	Warn("Can't match %s platform name to expected platforms.", *InExpectedPlatform);
	return false;
}

bool UPixoPlatformHMDLibrary::SaveGameToSlot(USaveGame* SaveGameObject, const FString& SlotName, const int32 UserIndex)
{
	// This is a wrapper around the functions reading to/from a byte array
	TArray<uint8> ObjectBytes;
	if (UGameplayStatics::SaveGameToMemory(SaveGameObject, ObjectBytes))
	{
		return SaveDataToSlot(ObjectBytes, SlotName, UserIndex);
	}
	return false;
}

USaveGame* UPixoPlatformHMDLibrary::LoadGameFromSlot(const FString& SlotName, const int32 UserIndex)
{
	// This is a wrapper around the functions reading to/from a byte array
	TArray<uint8> ObjectBytes;
	if (LoadDataFromSlot(ObjectBytes, SlotName, UserIndex))
	{
		return UGameplayStatics::LoadGameFromMemory(ObjectBytes);
	}

	return nullptr;
}

bool UPixoPlatformHMDLibrary::SaveDataToSlot(const TArray<uint8>& InSaveData, const FString& SlotName, const int32 UserIndex)
{
	if (InSaveData.Num() > 0 && SlotName.Len() > 0)
	{
		// Stuff that data into the save system with the desired file name
		return PlatformSaveGameSystem.SaveGame(false, *SlotName, UserIndex, InSaveData);
	}

	return false;
}

bool UPixoPlatformHMDLibrary::LoadDataFromSlot(TArray<uint8>& OutSaveData, const FString& SlotName, const int32 UserIndex)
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

#undef Fatal
#undef Error
#undef Warn
#undef Log