// Copyright Epic Games, Inc. All Rights Reserved.

#include "PixoBlueprintLibrary.h"
#include "PixoLauncherSubsystem.h"
#include "PixoBlueprints.h"

UPixoBlueprintLibrary::UPixoBlueprintLibrary(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
{

}

float UPixoBlueprintLibrary::PixoPlatformSampleFunction(float Param)
{
	return Param;
}

bool UPixoBlueprintLibrary::CompareVersionStrings(const FString& TargetVersion, const FString& CompareVersion)
{
	TArray<FString> VersionA;
	TArray<FString> VersionB;

	TargetVersion.ParseIntoArray(VersionA, TEXT("."));
	CompareVersion.ParseIntoArray(VersionB, TEXT("."));

	int MaxLength = FMath::Max(VersionA.Num(), VersionB.Num());

	for (int i = 0; i < MaxLength; ++i)
	{
		int NumberA = (i < VersionA.Num()) ? FCString::Atoi(*VersionA[i]) : 0;
		int NumberB = (i < VersionB.Num()) ? FCString::Atoi(*VersionB[i]) : 0;

		if (NumberA < NumberB)
		{
			return true;  // update required
		}
		else if (NumberA > NumberB)
		{
			return false; // target is newer, no update needed
		}
	}

	return false; // versions are equal
}

bool UPixoBlueprintLibrary::SaveLogin(UObject* WorldContextObject, const FString& LoginFileName, const FString& Username, const FString& Password)
{
	FPixoLogin Login;
	Login.Username = Username;
	Login.Password = Password;

	FString FileContent;
	const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&FileContent);
	FJsonSerializer::Serialize(Login.ToJsonObject().ToSharedRef(), Writer);

	UPixoLauncherSubsystem* LauncherSubsystem = GEngine->GetEngineSubsystem<UPixoLauncherSubsystem>();

	FString FileUri = LauncherSubsystem->WriteSharedFile(LoginFileName, FileContent);

	if (FileUri.IsEmpty())
	{
		return false;
	}

	return true;
}

FPixoLogin UPixoBlueprintLibrary::LoadLogin(UObject* WorldContextObject, const FString& LoginFileName)
{
	GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Purple, FString::Printf(TEXT("Loading login file %s"), *LoginFileName));
	
	FPixoLogin FoundLogin;

	UPixoLauncherSubsystem* LauncherSubsystem = GEngine->GetEngineSubsystem<UPixoLauncherSubsystem>();

	FString LoginContent = LauncherSubsystem->ReadSharedFile(LoginFileName);

	if (!LoginContent.IsEmpty())
	{
		GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Yellow, TEXT("Login content is not empty."));

		TSharedPtr<FJsonObject> LoginJsonObject = MakeShareable(new FJsonObject());
		TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(LoginContent);

		if (FJsonSerializer::Deserialize(JsonReader, LoginJsonObject))
		{
			GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Green, TEXT("Successful deserialization."));

			FoundLogin.Username = LoginJsonObject->GetStringField("username");
			FoundLogin.Password = LoginJsonObject->GetStringField("password");
		}
		else
		{
			// Remove the login file since it's probably an invalid format.
			LauncherSubsystem->DeleteSharedFileExist(LoginFileName);
		}
	}

	return FoundLogin;
}

FString UPixoBlueprintLibrary::GetFileContent(UObject* WorldContextObject, const FString& FileName)
{
	FString Result = "Reading file " + FileName;

	FPixoLogin FoundLogin;

	UPixoLauncherSubsystem* LauncherSubsystem = GEngine->GetEngineSubsystem<UPixoLauncherSubsystem>();

	FString LoginContent = LauncherSubsystem->ReadSharedFile(FileName);

	if (!LoginContent.IsEmpty())
	{
		Result = "Content is not empty.";

		TSharedPtr<FJsonObject> LoginJsonObject = MakeShareable(new FJsonObject());
		TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(LoginContent);

		if (FJsonSerializer::Deserialize(JsonReader, LoginJsonObject) && LoginJsonObject.IsValid())
		{
			Result = "Deserialization was successful!";

			FoundLogin.Username = LoginJsonObject->GetStringField("username");
			FoundLogin.Password = LoginJsonObject->GetStringField("password");
		}
	}

	return Result;
}