// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "PPlatformEventsLibrary.generated.h"

/* 
*	Function library class.
*	Each function in it is expected to be static and represents blueprint node that can be called in any blueprint.
*
*	When declaring function you can define metadata for the node. Key function specifiers will be BlueprintPure and BlueprintCallable.
*	BlueprintPure - means the function does not affect the owning object in any way and thus creates a node without Exec pins.
*	BlueprintCallable - makes a function which can be executed in Blueprints - Thus it has Exec pins.
*	DisplayName - full name of the node, shown when you mouse over the node and in the blueprint drop down menu.
*				Its lets you name the node using characters not allowed in C++ function names.
*	CompactNodeTitle - the word(s) that appear on the node.
*	Keywords -	the list of keywords that helps you to find node when you search for it using Blueprint drop-down menu. 
*				Good example is "Print String" node which you can find also by using keyword "log".
*	Category -	the category your node will be under in the Blueprint drop-down menu.
*
*	For more info on custom blueprint nodes visit documentation:
*	https://wiki.unrealengine.com/Custom_Blueprint_Node_Creation
*/
UCLASS()
class UPPlatformEventsLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_UCLASS_BODY()

public: // C++ only!

	// All functions here are C++ only
	static void DownloadStarted(const FString& Name, int DownloadSize);

	static void DownloadCompleted(const FString& Name);

	static void DownloadCanceled(const FString& Name);

	static void DownloadFailed(const FString& Name);

	static void DownloadProgressed(const FString& Name, float ProgressPercentage);

	static void ExtractionStarted(const FString& Name);

	static void ExtractionCompleted(const FString& Name);

	static void InstallReady(FString PackageName, long InstallSize);

	static void InstallationStarted(FString PackageName);

	static void InstallationCompleted(FString PackageName);
	
	static void InstallationCanceled(FString PackageName);
	
	static void InstallationFailed(FString PackageName);

	static void InstallationProgressed(FString PackageName, float ProgressPercentage);

	static void UninstallationStarted(FString PackageName);

	static void UninstallationCompleted(FString PackageName);

	static void UninstallationCanceled(FString PackageName);

	static void UninstallationFailed(FString PackageName);
};
