#pragma once

#include "Containers/UnrealString.h"

class IPPlatformUtilitiesInterface
{
public:
	virtual bool IsApplicationInstalled(const FString& Name) = 0;
	virtual bool LaunchApplication(const FString& ApplicationName, const FString& ExtraKey, const FString& ExtraValue) = 0;
	virtual bool CheckInternetConnection() = 0;
	virtual bool InstallApplication(const FString& Url) = 0;
	virtual bool UninstallApplication(const FString& Name) = 0;
	virtual FString GetSerialNumber() = 0;
	virtual void LogToJava(const FString& Message) = 0;
};
