// Copyright(c) 2017-2022 PixoVR, LLC. All Rights Reserved.

#include "PPlatformUtilities.h"
#include "Runtime/Engine/Classes/Kismet/KismetSystemLibrary.h"
#include "PPlatformEventsLibrary.h"

DEFINE_LOG_CATEGORY_STATIC(LogAndroidNativePlatformUtils, Log, All);

#define Log(pmt, ...) UE_LOG(LogAndroidNativePlatformUtils, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogAndroidNativePlatformUtils, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogAndroidNativePlatformUtils, Fatal, TEXT(pmt), ##__VA_ARGS__)

// Downloads
extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadStartedCallback(JNIEnv* Environment, jclass JavaClass, int DownloadSize)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, DownloadSize]()
		{
			UPPlatformEventsLibrary::DownloadStarted(TEXT(""), DownloadSize);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadCompleteCallback(JNIEnv* Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPPlatformEventsLibrary::DownloadCompleted(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadCanceledCallback(JNIEnv* Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPPlatformEventsLibrary::DownloadCanceled(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadFailedCallback(JNIEnv * Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPPlatformEventsLibrary::DownloadFailed(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadProgressCallback(JNIEnv * Environment, jclass JavaClass, float ProgressPercentage)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, ProgressPercentage]()
		{
			UPPlatformEventsLibrary::DownloadProgressed(TEXT(""), ProgressPercentage);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

// Extraction
extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePExtractionStartedCallback(JNIEnv* Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPPlatformEventsLibrary::ExtractionStarted(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePExtractionCompletedCallback(JNIEnv* Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPPlatformEventsLibrary::ExtractionCompleted(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

// Other Notification Events
extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePInstallReadyCallback(JNIEnv* Environment, jclass JavaClass, jstring PackageName, long InstallSize)
{
	FString PackageNameString;
	if(PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
		Log("Download Complete for: PackageName: %s, InstallSize: %d, ", *PackageNameString, InstallSize);
	}
	else
	{
		Log("Download failed: Invalid Param: PackageName");
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::InstallReady(PackageNameString, InstallSize);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

// Installation
extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePInstallationStartedCallback(JNIEnv* Environment, jclass JavaClass, jstring PackageName)
{
	FString PackageNameString;
	if(PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::InstallationStarted(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePInstallationCompletedCallback(JNIEnv* Environment, jclass JavaClass, jstring PackageName)
{
	FString PackageNameString;
	if(PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::InstallationCompleted(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePInstallationCanceledCallback(JNIEnv* Environment, jclass JavaClass, jstring PackageName)
{
	FString PackageNameString;
	if(PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::InstallationCanceled(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePInstallationFailedCallback(JNIEnv* Environment, jclass JavaClass, jstring PackageName)
{
	FString PackageNameString;
	if(PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::InstallationFailed(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePInstallationProgressedCallback(JNIEnv * Environment, jclass JavaClass, jstring PackageName, float ProgressPercentage)
{
	FString PackageNameString;
	if (PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString, ProgressPercentage]()
		{
			UPPlatformEventsLibrary::InstallationProgressed(PackageNameString, ProgressPercentage);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

// Uninstallation
extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePUninstallationStartedCallback(JNIEnv * Environment, jclass JavaClass, jstring PackageName)
{
	FString PackageNameString;
	if (PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::UninstallationStarted(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePUninstallationCompletedCallback(JNIEnv* Environment, jclass JavaClass, jstring PackageName)
{
	FString PackageNameString;
	if(PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::UninstallationCompleted(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePUninstallationFailedCallback(JNIEnv* Environment, jclass JavaClass, jstring PackageName)
{
	FString PackageNameString;
	if(PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::UninstallationFailed(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePUninstallationCanceledCallback(JNIEnv* Environment, jclass JavaClass, jstring PackageName)
{
	FString PackageNameString;
	if(PackageName != nullptr)
	{
		const char* Path = Environment->GetStringUTFChars(PackageName, NULL);
		PackageNameString = UTF8_TO_TCHAR(Path);
		Environment->ReleaseStringUTFChars(PackageName, Path);
	}

	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, PackageNameString]()
		{
			UPPlatformEventsLibrary::UninstallationCanceled(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

#undef Log
#undef Warn
#undef Fatal