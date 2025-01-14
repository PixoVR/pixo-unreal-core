// Copyright 2022 PixoVR Corp. All Rights Reserved.

#include "PixoConfigLibrary.h"
#include "Interfaces/IPluginManager.h"
#include "HeadMountedDisplayFunctionLibrary.h"

#define PicoNeo3Model "Pico Neo 3"
#define ViveFocus3Model "Vive Focus 3"
#define ViveFocusVisionModel "Vive Focus Vision"
#define MetaQuest2Model "Quest"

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

const TArray<FString> PicoNeo4UltraModels =
{
	"A94Y0"
};

#define PicoNeo4Model PicoNeo4Models[0]
#define PicoNeo4UltraModel PicoNeo4UltraModels[0]

#if !PLATFORM_ANDROID
#define CurrentModel PicoNeo4UltraModel
#define CurrentDevice "Pico 4 Ultra"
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

	if (DeviceName.Contains("Pico") || DeviceName.Contains("None"))
	{
		if (DeviceName.Contains("Pico 4 Ultra"))
		{
			return "pico4ultra";
		}
		else if (DeviceName.Contains("Pico 4"))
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
		else if (DeviceModel.Equals("VIVE Focus Vision", ESearchCase::IgnoreCase))
		{
			return "htcfocusvision";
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
		if (DeviceName.Contains("Quest 3"))
		{
			return "oculusquest3";
		}
		else
		{
			return "oculusquest2";
		}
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