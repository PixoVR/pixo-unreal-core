// Copyright(c) 2017-2022 PixoVR, LLC. All Rights Reserved.

#include "PPlatformUtilities.h"
#include "Runtime/Engine/Classes/Kismet/KismetSystemLibrary.h"

DEFINE_LOG_CATEGORY_STATIC(LogAndroidPlatformUtilities, Log, All);

#define Log(pmt, ...) UE_LOG(LogAndroidPlatformUtilities, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogAndroidPlatformUtilities, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogAndroidPlatformUtilities, Fatal, TEXT(pmt), ##__VA_ARGS__)

FPPlatformUtilities::FPPlatformUtilities()
{
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jclass JavaClassClass = Env->FindClass("java/lang/Class");
		jmethodID JavaGetClassNameMethod = Env->GetMethodID(JavaClassClass, "getName", "()Ljava/lang/String;");
		jstring JavaActivityClassID = (jstring)Env->CallObjectMethod(FJavaWrapper::GameActivityClassID, JavaGetClassNameMethod);
		const char* GameActivityClassName = Env->GetStringUTFChars(JavaActivityClassID, 0);
		Log("Assigned Java functions for class %s", GameActivityClassName);
		Env->ReleaseStringUTFChars(JavaActivityClassID, GameActivityClassName);

		IsApplicationInstalledFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_IsPackageInstalled", "(Ljava/lang/String;)Z", false);
		LaunchApplicationFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_LaunchPackage", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Z", false);
		InstallApplicationFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_InstallApplication", "(Ljava/lang/String;)Z", false);
		LogToJavaFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_Log", "(Ljava/lang/String;)V", false);
		//CheckInternetConnectionFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_PixoVRCheckInternetConnection", "()Z", false);
		//DownloadAndUpdateFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_DownloadAndUpdateFile", "(Ljava/lang/String;)V", false);
		//DownloadApplicationFunction= FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_DownloadApplication", "(Ljava/lang/String;J)V", false);
		//
		//UninstallApplicationFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_UninstallApplication", "(Ljava/lang/String;)Z", false);
		//IsInstalledOrNotFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_IsInstalledOrNot", "(Ljava/lang/String;)Z", false);
		//
		//GetSerialNumberFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_GetSerialNumber", "()Ljava/lang/String;", false);
	}
}

FPPlatformUtilities::~FPPlatformUtilities()
{
}

bool FPPlatformUtilities::IsApplicationInstalled(const FString& ApplicationName)
{
	bool bResult = false;
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto PackageNameArg = FJavaHelper::ToJavaString(Env, ApplicationName);
		bResult = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, FPPlatformUtilities::IsApplicationInstalledFunction, *PackageNameArg);
	}

	Log("Android UPPlatformSubsystem::IsApplicationInstalledFunction: %d", bResult);
	return bResult;
}

bool FPPlatformUtilities::LaunchApplication(const FString& ApplicationName, const FString& ExtraKey, const FString& ExtraValue)
{
	bool bResult = false;
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto ApplicationNameArg = FJavaHelper::ToJavaString(Env, ApplicationName);
		auto ExtraKeyArg = FJavaHelper::ToJavaString(Env, ExtraKey);
		auto ExtraValueArg = FJavaHelper::ToJavaString(Env, ExtraValue);
		bResult = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, FPPlatformUtilities::LaunchApplicationFunction, *ApplicationNameArg, *ExtraKeyArg, *ExtraValueArg);
	}

	Log("Android FPPlatformUtilities::LaunchApplication: %s, %s : %s", *ApplicationName, *ExtraKey, *ExtraValue);
	return bResult;
}

bool FPPlatformUtilities::CheckInternetConnection()
{
	bool bResult = false;
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		bResult = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, FPPlatformUtilities::CheckInternetConnectionFunction);
	}

	Log("Android FPPlatformUtilities::CheckInternetConnection: %d", bResult);
	return bResult;
}

bool FPPlatformUtilities::InstallApplication(const FString& Url)
{
	bool Result = false;
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaUrl = Env->NewStringUTF(TCHAR_TO_UTF8(*Url));
		Result = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, FPPlatformUtilities::InstallApplicationFunction, JavaUrl);
		Env->DeleteLocalRef(JavaUrl);
	}
	Log("Android FPPlatformUtilities::InstallApplication: %s", *Url);
	return Result;
}

bool FPPlatformUtilities::UninstallApplication(const FString& Name)
{
	bool Result = false;
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaString = Env->NewStringUTF(TCHAR_TO_UTF8(*Name));
		Result = FJavaWrapper::CallBooleanMethod(Env, FJavaWrapper::GameActivityThis, FPPlatformUtilities::UninstallApplicationFunction, JavaString);
		Env->DeleteLocalRef(JavaString);
	} 
	Log("FPPlatformUtilities::UninstallApplication: %s", *Name);
	return Result;
}

FString FPPlatformUtilities::GetSerialNumber()
{
	FString DeviceId = FGenericPlatformMisc::GetDeviceId();
	Log("FPPlatformUtilities::GetSerialNumber: %s", *DeviceId);
	return DeviceId;
}

void FPPlatformUtilities::LogToJava(const FString& Message)
{
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring JavaString = Env->NewStringUTF(TCHAR_TO_UTF8(*Message));
		FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, FPPlatformUtilities::LogToJavaFunction, JavaString);
		Env->DeleteLocalRef(JavaString);
	}
	Log("FPPlatformUtilities::LogToJava: %s", *Message);
}

#undef Log
#undef Warn
#undef Fatal