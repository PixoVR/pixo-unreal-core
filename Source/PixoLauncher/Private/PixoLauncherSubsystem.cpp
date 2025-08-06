// Copyright 2023 PixoVR Corp. All Rights Reserved.


#include "PixoLauncherSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogPixoLauncherSubsystem, Log, All);

#define Log(pmt, ...)	UE_LOG(LogPixoLauncherSubsystem, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...)	UE_LOG(LogPixoLauncherSubsystem, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoLauncherSubsystem, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoLauncherSubsystem, Fatal, TEXT(pmt), ##__VA_ARGS__)

UPixoLauncherSubsystem* UPixoLauncherSubsystem::SubsystemInstance;

UPixoLauncherSubsystem::UPixoLauncherSubsystem()
	: UEngineSubsystem()
{

}

void UPixoLauncherSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	SubsystemInstance = this;
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		LogAllPackagesFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_LogAllPackages", "()V", false);
		IsApplicationInstalledFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_PixoIsPackageInstalled", "(Ljava/lang/String;)Z", false);
		LaunchApplicationFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_Launch", "(Ljava/lang/String;[Ljava/lang/String;[Ljava/lang/String;)Z", false);
		LaunchURLFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_OpenURL", "(Ljava/lang/String;)V", false);
		AndroidLogFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_Log", "(Ljava/lang/String;)V", false);
		GetIntentDataFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_GetIntentData", "()Ljava/lang/String;", false);
		GetApplicationExtraFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_GetApplicationExtra", "(Ljava/lang/String;)Ljava/lang/String;", false);
		InstallApplicationFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_InstallApplication", "(Ljava/lang/String;Ljava/lang/String;)Z", false);
		UninstallApplicationFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_UninstallApplication", "(Ljava/lang/String;)Z", false);
		GetApplicationVersionNameFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_GetApplicationVersionName", "(Ljava/lang/String;)Ljava/lang/String;", false);
		GetDeviceSerialNumberFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_GetDeviceSerialNumber", "()Ljava/lang/String;", false);
		GetIsDeviceManagedByManageXRFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_IsDeviceOwner", "()Z", false);
	
		DoesSharedFileExistsFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_FileExists", "(Ljava/lang/String;)Z", false);
		WriteSharedFileFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_WriteFileToSharedStorage", "(Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;", false);
		ReadSharedFileFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_ReadFileFromSharedStorage", "(Ljava/lang/String;)Ljava/lang/String;", false);
		DeleteSharedFileFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_DeleteFileFromSharedStorage", "(Ljava/lang/String;)Z", false);
	}
#endif
}

void UPixoLauncherSubsystem::Deinitialize()
{
	SubsystemInstance = nullptr;
}

UPixoLauncherSubsystem* UPixoLauncherSubsystem::GetInstance()
{
	return SubsystemInstance;
}

void UPixoLauncherSubsystem::OutputAllInstalledPackages()
{
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, LogAllPackagesFunction);
	}

	Log("UPixoLauncherSubsystem::OutputAllInstalledPackages");
#endif
}

void UPixoLauncherSubsystem::AndroidLog(const FString& Log)
{
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto LogArg = FJavaHelper::ToJavaString(Env, Log);
		FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, AndroidLogFunction, *LogArg);
	}

	Log("UPixoLauncherSubsystem::AndroidLog: %s", *Log);
#endif
}

bool UPixoLauncherSubsystem::IsApplicationInstalled(const FString& ApplicationName)
{
	bool bResult = false;
	AndroidLog("Checking if application is installed.");
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		AndroidLog("Found a valid environment.");
		auto PackageNameArg = FJavaHelper::ToJavaString(Env, ApplicationName);
		bResult = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, IsApplicationInstalledFunction, *PackageNameArg);
		//FJavaWrapper::AndroidThunkJava_IsPackageInstalled
	}

	AndroidLog("UPixoLauncherSubsystem::IsApplicationInstalledFunction");
	Log("UPixoLauncherSubsystem::IsApplicationInstalledFunction: %d", bResult);
#endif
	return bResult;
}

bool UPixoLauncherSubsystem::LaunchApplication(const FString& ApplicationName, const TArray<FString>& ExtraKey, const TArray<FString>& ExtraValue)
{
	bool bResult = false;
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto ApplicationNameArg = FJavaHelper::ToJavaString(Env, ApplicationName);

		// Convert scope array into java fields
		auto ExtraKeyArg = NewScopedJavaObject(Env, (jobjectArray)Env->NewObjectArray(ExtraKey.Num(), FJavaWrapper::JavaStringClass, nullptr));
		auto ExtraValueArg = NewScopedJavaObject(Env, (jobjectArray)Env->NewObjectArray(ExtraKey.Num(), FJavaWrapper::JavaStringClass, nullptr));
		for (uint32 Param = 0; Param < ExtraKey.Num(); Param++)
		{
			Log("UPixoLauncherSubsystem::LaunchApplication: %s - %s", *ExtraKey[Param], *ExtraValue[Param]);
			auto KeyStringValue = FJavaHelper::ToJavaString(Env, ExtraKey[Param]);
			Env->SetObjectArrayElement(*ExtraKeyArg, Param, *KeyStringValue);

			auto ValueStringValue = FJavaHelper::ToJavaString(Env, ExtraValue[Param]);
			Env->SetObjectArrayElement(*ExtraValueArg, Param, *ValueStringValue);
}
		bResult = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, LaunchApplicationFunction, *ApplicationNameArg, *ExtraKeyArg, *ExtraValueArg);
	}

	Log("UPixoLauncherSubsystem::LaunchApplication: %s, %i : %i", *ApplicationName, ExtraKey.Num(), ExtraValue.Num());
#endif
	return bResult;
}

FString UPixoLauncherSubsystem::GetIntentData()
{
	FString ReturnedExtraValue = FString("");
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto JavaKeyValue = (jstring)FJavaWrapper::CallObjectMethod(Env, FJavaWrapper::GameActivityThis, GetIntentDataFunction);
		ReturnedExtraValue = FJavaHelper::FStringFromLocalRef(Env, JavaKeyValue);
	}

	Log("UPixoLauncherSubsystem::GetIntentData: %s", *ReturnedExtraValue);
#endif
	return ReturnedExtraValue;
}

FString UPixoLauncherSubsystem::GetApplicationExtra(const FString& ExtraKey)
{
	FString ReturnedExtraValue = FString("");
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto ExtraKeyArg = FJavaHelper::ToJavaString(Env, ExtraKey);
		auto JavaKeyValue = (jstring)FJavaWrapper::CallObjectMethod(Env, FJavaWrapper::GameActivityThis, GetApplicationExtraFunction, *ExtraKeyArg);
		ReturnedExtraValue = FJavaHelper::FStringFromLocalRef(Env, JavaKeyValue);
	}

	Log("UPixoLauncherSubsystem::GetApplicationExtra: %s", *ReturnedExtraValue);
#endif
	return ReturnedExtraValue;
}

FString UPixoLauncherSubsystem::GetApplicationVersionName(const FString& ApplicationName)
{
	FString ReturnedApplicationName = FString("");
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto ApplicationNameArg = FJavaHelper::ToJavaString(Env, ApplicationName);
		auto JavaApplicationVersionName = (jstring)FJavaWrapper::CallObjectMethod(Env, FJavaWrapper::GameActivityThis, GetApplicationVersionNameFunction, *ApplicationNameArg);
		ReturnedApplicationName = FJavaHelper::FStringFromLocalRef(Env, JavaApplicationVersionName);
	}

	Log("UPixoLauncherSubsystem::GetApplicationVersionName: %s", *ReturnedApplicationName);
#endif
	return ReturnedApplicationName;
}

bool UPixoLauncherSubsystem::InstallApplication(UObject* WorldContextObject, const FString& ApkName, const FString& Url)
{
	bool Result = false;
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaUrl = Env->NewStringUTF(TCHAR_TO_UTF8(*Url));
		jstring JavaApk = Env->NewStringUTF(TCHAR_TO_UTF8(*ApkName));
		Result = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, InstallApplicationFunction, JavaApk, JavaUrl);
		Env->DeleteLocalRef(JavaApk);
		Env->DeleteLocalRef(JavaUrl);
	}
	Log("Android UPixoLauncherSubsystem::InstallApplication: %s", *Url);
#elif PLATFORM_WINDOWS
	UWorld* World = WorldContextObject->GetWorld();

	if (World)
	{
		AActor* MockDownloader = World->SpawnActor(MockDownloaderClass);
		OnMockerSpawned.Broadcast(MockDownloader, ApkName, Url);
		Result = true;
	}
#endif
	return Result;
}

bool UPixoLauncherSubsystem::UninstallApplication(UObject* WorldContextObject, const FString& ApkName)
{
	bool Result = false;
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaApk = Env->NewStringUTF(TCHAR_TO_UTF8(*ApkName));
		Result = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, UninstallApplicationFunction, JavaApk);
		Env->DeleteLocalRef(JavaApk);
	}
	Log("Android UPixoLauncherSubsystem::UninstallApplication: %s", *ApkName);
#endif
	return Result;
}

void UPixoLauncherSubsystem::LaunchURL(const FString& URL)
{
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto Argument = FJavaHelper::ToJavaString(Env, URL);
		FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, LaunchURLFunction, *Argument);
	}
#endif
}

bool UPixoLauncherSubsystem::DoesSharedFileExist(const FString& FileName)
{
	bool Result = false;
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaFileName = Env->NewStringUTF(TCHAR_TO_UTF8(*FileName));
		Result = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, DoesSharedFileExistsFunction, JavaFileName);
		Env->DeleteLocalRef(JavaFileName);
}
	Log("Android UPixoLauncherSubsystem::DoesSharedFileExist: %s", *FileName);
#endif
	return Result;
}

FString UPixoLauncherSubsystem::WriteSharedFile(const FString& FileName, const FString& FileContent)
{
	FString FileUri = FString("");
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaFileName = Env->NewStringUTF(TCHAR_TO_UTF8(*FileName));
		jstring JavaFileContent = Env->NewStringUTF(TCHAR_TO_UTF8(*FileContent));
		auto JavaFileUri = (jstring)FJavaWrapper::CallObjectMethod(Env, FJavaWrapper::GameActivityThis, WriteSharedFileFunction, JavaFileName, JavaFileContent);
		Env->DeleteLocalRef(JavaFileName);
		Env->DeleteLocalRef(JavaFileContent);
		FileUri = FJavaHelper::FStringFromLocalRef(Env, JavaFileUri);
	}
	Log("Android UPixoLauncherSubsystem::WriteSharedFile: %s", *FileName);
#endif
	return FileUri;
}

FString UPixoLauncherSubsystem::ReadSharedFile(const FString& FileName)
{
	FString FileContent = FString("");
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaFileName = Env->NewStringUTF(TCHAR_TO_UTF8(*FileName));
		auto JavaFileContent = (jstring)FJavaWrapper::CallObjectMethod(Env, FJavaWrapper::GameActivityThis, ReadSharedFileFunction, JavaFileName);
		Env->DeleteLocalRef(JavaFileName);
		FileContent = FJavaHelper::FStringFromLocalRef(Env, JavaFileContent);
	}
	Log("Android UPixoLauncherSubsystem::ReadSharedFile: %s", *FileName);
#endif
	return FileContent;
}

bool UPixoLauncherSubsystem::DeleteSharedFileExist(const FString& FileName)
{
	bool Result = false;
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaFileName = Env->NewStringUTF(TCHAR_TO_UTF8(*FileName));
		Result = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, DeleteSharedFileFunction, JavaFileName);
		Env->DeleteLocalRef(JavaFileName);
}
	Log("Android UPixoLauncherSubsystem::DeleteSharedFileExist: %s", *FileName);
#endif
	return Result;
}

void UPixoLauncherSubsystem::SetMockDownloader(UClass* MockClass)
{
#if PLATFORM_WINDOWS
	MockDownloaderClass = MockClass;
#endif
}

FString UPixoLauncherSubsystem::GetDeviceSerialNumber()
{
	FString ReturnedExtraValue = FString("");
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto JavaKeyValue = (jstring)FJavaWrapper::CallObjectMethod(Env, FJavaWrapper::GameActivityThis, GetDeviceSerialNumberFunction);
		ReturnedExtraValue = FJavaHelper::FStringFromLocalRef(Env, JavaKeyValue);
	}
	Log("Android UPixoLauncherSubsystem::GetDeviceSerialNumber: %s", *ReturnedExtraValue);
#else
       ReturnedExtraValue = TEXT("");
#endif
	return ReturnedExtraValue;
}

bool UPixoLauncherSubsystem::IsDeviceOwnedByManageXR()
{
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jboolean bIsDeviceOwned = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, GetIsDeviceManagedByManageXRFunction);
		return bIsDeviceOwned == JNI_TRUE;
	}
#endif
	return false;
}

bool UPixoLauncherSubsystem::UsesMocker()
{
	bool UseMocker = false;
#if PLATFORM_WINDOWS
	UseMocker = true;
#endif
	return UseMocker;
}

#undef Fatal
#undef Error
#undef Warn
#undef Log