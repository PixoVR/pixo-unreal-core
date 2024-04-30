// Copyright Epic Games, Inc. All Rights Reserved.

#include "PixoBlueprintLibrary.h"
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

