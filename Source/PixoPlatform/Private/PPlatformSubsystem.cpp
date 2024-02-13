// Copyright 2023 PixoVR Corp. All Rights Reserved.

#include "PPlatformSubsystem.h"

#include "PixoPlatformHMDLibrary.h"
#include "Interfaces/PPlatformUtilitiesInterface.h"
#if PLATFORM_ANDROID
#include "Android/PPlatformUtilities.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogPPlatformSubsystem, Log, All);

#define Log(pmt, ...)	UE_LOG(LogPPlatformSubsystem, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...)	UE_LOG(LogPPlatformSubsystem, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPPlatformSubsystem, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPPlatformSubsystem, Fatal, TEXT(pmt), ##__VA_ARGS__)

UPPlatformSubsystem* UPPlatformSubsystem::SubsystemInstance;

UPPlatformSubsystem::UPPlatformSubsystem()
	: UGameInstanceSubsystem()
{

}

void UPPlatformSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	SubsystemInstance = this;
#if PLATFORM_ANDROID
	PlatformUtilityLibrary = new FPPlatformUtilities();
#endif
	// We're overriding this project directory. Much better. 10/10
	FGenericPlatformMisc::SetOverrideProjectDir(FPaths::ProjectPersistentDownloadDir());
}

void UPPlatformSubsystem::Deinitialize()
{
	SubsystemInstance = nullptr;
}

UPPlatformSubsystem* UPPlatformSubsystem::GetInstance()
{
	return SubsystemInstance;
}

bool UPPlatformSubsystem::IsApplicationInstalled(const FString& ApplicationName)
{
	Log("UPPlatformSubsystem::IsApplicationInstalled");
	bool bResult = false;
	if (PlatformUtilityLibrary != nullptr)
	{
		Log("Valid utility library.");
		bResult = PlatformUtilityLibrary->IsApplicationInstalled(ApplicationName);
	}

	return bResult;
}

bool UPPlatformSubsystem::LaunchApplication(const FString& ApplicationName, const FString& ExtraKey, const FString& ExtraValue)
{
	Log("UPPlatformSubsystem::LaunchApplication");
	bool bResult = false;
	if (PlatformUtilityLibrary != nullptr)
	{
		Log("Valid utility library.");
		bResult = PlatformUtilityLibrary->LaunchApplication(ApplicationName, ExtraKey, ExtraValue);
	}

	return bResult;
}

bool UPPlatformSubsystem::InstallApplication(const FString& Url)
{
	Log("UPPlatformSubsystem::InstallApplication");
	bool bResult = false;
	if (PlatformUtilityLibrary != nullptr)
	{
		Log("Valid utility library.");
		bResult = PlatformUtilityLibrary->InstallApplication(Url);
	}

	return bResult;
}

void UPPlatformSubsystem::LogToJava(const FString& Message)
{
	Log("UPPlatformSubsystem::LogToJava %s", *Message);
	if (PlatformUtilityLibrary != nullptr)
	{
		Log("Valid utility library.");
		PlatformUtilityLibrary->LogToJava(Message);
	}
}


#undef Fatal
#undef Error
#undef Warn
#undef Log