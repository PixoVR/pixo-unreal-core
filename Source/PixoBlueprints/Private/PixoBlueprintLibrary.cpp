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

bool UPixoBlueprintLibrary::CompareVersionStrings(const FString& VersionStringA, const FString& VersionStringB)
{
	TArray<FString> VersionA;
	TArray<FString> VersionB;

	VersionStringA.ParseIntoArray(VersionA, TEXT("."));
	VersionStringB.ParseIntoArray(VersionB, TEXT("."));

	for (int i = 0; i < VersionA.Num() && i < VersionB.Num(); ++i)
	{
		int NumberA = FCString::Atoi(*VersionA[i]);
		int NumberB = FCString::Atoi(*VersionB[i]);

		if (NumberA != NumberB)
		{
			return NumberA > NumberB;
		}
	}

	// If all parts are equal, return based on the number of parts
	return VersionA.Num() >= VersionB.Num();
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