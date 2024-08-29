// Copyright 2022 PixoVR Corp. All Rights Reserved.

#include "PixoConfigLibrary.h"
#include "Interfaces/IPluginManager.h"
#include "HeadMountedDisplayFunctionLibrary.h"

#define PicoNeo3 "Pico Neo 3"
#define ViveFocus3 "Vive Focus 3"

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

#if !PLATFORM_ANDROID
#define CurrentModel PicoNeo4Models[0]
#endif

bool UPConfigLibrary::SetActiveConfiguration(const FString& Configuration)
{
	return GetConfig()->SetActiveConfiguration(Configuration);
}

UPixoConfigSettings* UPConfigLibrary::GetCurrentConfiguration()
{
	return GetConfig()->GetCurrentConfiguration();
}

FString UPConfigLibrary::GetCurrentPlatform()
{
	const FString DeviceName = UHeadMountedDisplayFunctionLibrary::GetHMDDeviceName().ToString();

#if PLATFORM_ANDROID
	const FString DeviceModel = FAndroidMisc::GetDeviceModel();
#else
	const FString DeviceModel = CurrentModel;
#endif

	UE_LOG(LogTemp, Log, TEXT("UPConfigLibrary::GetCurrentPlatform: DeviceName: %s, DeviceModel: %s"), *DeviceName, *DeviceModel);

	auto CheckExistingModels = [DeviceModel](const FString& InModel)
		{
			return InModel.Equals(DeviceModel, ESearchCase::IgnoreCase);
		};

	if (DeviceName.Contains("Pico"))
	{
		if (PicoNeo4Models.ContainsByPredicate(CheckExistingModels))
		{
			return "pico4";
		}
		else if (DeviceModel.Equals("Pico Neo 3"))
		{
			return "pico3";
		}
		else if (DeviceModel.Equals("Pico Neo 2"))
		{
			return "pico2";
		}
	}
	else if (DeviceName.Equals("WaveVR") || DeviceName.Equals("WAVE:SUE", ESearchCase::IgnoreCase))
	{
		if (DeviceModel.Equals("VIVE Focus 3", ESearchCase::IgnoreCase))
		{
			return "htcfocus3";
		}
		else
		{
			return "htcfocusplus";
		}
	}
	else if (DeviceName.Contains("Monado"))
	{
		return "lenovovrx";
	}
	else if (DeviceName.Equals("OculusHMD"))
	{
		return "oculusquest";
	}
	else if (DeviceModel.Contains("Quest"))
	{
		return "oculusquest2";
	}
	else if (DeviceName.Equals("SteamVR"))
	{
		return "htcvive";
	}

	return { };
}

FString UPConfigLibrary::GetHMDDeviceModel()
{
#if PLATFORM_ANDROID
	return FAndroidMisc::GetDeviceModel();
#else
	return CurrentModel;
#endif
}

FString UPConfigLibrary::GetHMDDeviceName()
{
	return UHeadMountedDisplayFunctionLibrary::GetHMDDeviceName().ToString();
}