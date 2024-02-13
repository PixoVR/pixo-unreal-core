// Copyright(c) 2017-2020 Pixo Group. All Rights Reserved.

#pragma once

#include "Interfaces/PPlatformUtilitiesInterface.h"
#include "Android/AndroidJNI.h"
#include "Android/AndroidApplication.h"

#include <android_native_app_glue.h>

class FPPlatformUtilities : public IPPlatformUtilitiesInterface
{
public:
	FPPlatformUtilities();
	virtual ~FPPlatformUtilities();

	virtual bool IsApplicationInstalled(const FString& ApplicationName) override;
	virtual bool LaunchApplication(const FString& ApplicationName, const FString& ExtraKey, const FString& ExtraValue) override;
	virtual bool CheckInternetConnection() override;
	virtual bool InstallApplication(const FString& Url) override;
	virtual bool UninstallApplication(const FString& Name) override;
	virtual FString GetSerialNumber() override;
	virtual void LogToJava(const FString& Message) override;

#if PLATFORM_ANDROID
	jclass PlatformClassID;
	jmethodID LaunchApplicationFunction;
	jmethodID IsApplicationInstalledFunction;
	jmethodID CheckInternetConnectionFunction;
	jmethodID UninstallApplicationFunction;
	jmethodID InstallApplicationFunction;
	jmethodID GetSerialNumberFunction;
	jmethodID LogToJavaFunction;
#endif
};
