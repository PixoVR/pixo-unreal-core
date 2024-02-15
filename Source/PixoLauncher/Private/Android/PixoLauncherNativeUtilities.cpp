// Copyright(c) 2017-2022 PixoVR, LLC. All Rights Reserved.

#include "Runtime/Engine/Classes/Kismet/KismetSystemLibrary.h"
#include "PixoLauncherBlueprintLibrary.h"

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
			UPixoLauncherBlueprintLibrary::DownloadStarted(TEXT(""), DownloadSize);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadCompleteCallback(JNIEnv* Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPixoLauncherBlueprintLibrary::DownloadCompleted(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadCanceledCallback(JNIEnv* Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPixoLauncherBlueprintLibrary::DownloadCanceled(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadFailedCallback(JNIEnv * Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPixoLauncherBlueprintLibrary::DownloadFailed(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePDownloadProgressCallback(JNIEnv * Environment, jclass JavaClass, float ProgressPercentage)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&, ProgressPercentage]()
		{
			UPixoLauncherBlueprintLibrary::DownloadProgressed(TEXT(""), ProgressPercentage);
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
			UPixoLauncherBlueprintLibrary::ExtractionStarted(TEXT(""));
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

extern "C" JNIEXPORT void JNICALL Java_com_Pixo_PixoPlatform_PixoEventNotifier_nativePExtractionCompletedCallback(JNIEnv* Environment, jclass JavaClass)
{
	if (FTaskGraphInterface::IsRunning())
	{
		FGraphEventRef EventRef = FFunctionGraphTask::CreateAndDispatchWhenReady([&]()
		{
			UPixoLauncherBlueprintLibrary::ExtractionCompleted(TEXT(""));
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
			UPixoLauncherBlueprintLibrary::InstallReady(PackageNameString, InstallSize);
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
			UPixoLauncherBlueprintLibrary::InstallationStarted(PackageNameString);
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
			UPixoLauncherBlueprintLibrary::InstallationCompleted(PackageNameString);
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
			UPixoLauncherBlueprintLibrary::InstallationCanceled(PackageNameString);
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
			UPixoLauncherBlueprintLibrary::InstallationFailed(PackageNameString);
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
			UPixoLauncherBlueprintLibrary::InstallationProgressed(PackageNameString, ProgressPercentage);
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
			UPixoLauncherBlueprintLibrary::UninstallationStarted(PackageNameString);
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
			UPixoLauncherBlueprintLibrary::UninstallationCompleted(PackageNameString);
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
			UPixoLauncherBlueprintLibrary::UninstallationFailed(PackageNameString);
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
			UPixoLauncherBlueprintLibrary::UninstallationCanceled(PackageNameString);
		}, TStatId(), NULL, ENamedThreads::GameThread);
	}
}

#undef Log
#undef Warn
#undef Fatal