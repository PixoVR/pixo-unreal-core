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

