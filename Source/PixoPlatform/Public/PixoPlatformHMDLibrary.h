// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "PixoPlatformHMDLibrary.generated.h"

class USaveGame;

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
class UPixoPlatformHMDLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_UCLASS_BODY()

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Get HMD Model", Keywords = "PixoPlatform HMD Head Mounted Display Device Model"), Category = "Pixo Platform|HMD")
	static FString GetHMDModel();

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Get Expected Platforms", Keywords = "PixoPlatform expected platform names HMD"), Category = "Pixo Platform|HMD")
	static TArray<FString> GetExpectedPlatformNames();

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Is Current HMD Platform", Keywords = "PixoPlatform current platform"), Category = "Pixo Platform|HMD")
	static bool IsCurrentPlatform(const FString& InExpectedPlatform);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Save Game To HMD Safe Slot", Keywords = "PixoPlatform save game HMD"), Category = "Pixo Platform|HMD")
	static bool SaveGameToSlot(USaveGame* SaveGameObject, const FString& SlotName, const int32 UserIndex);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Load Game From HMD Safe Slot", Keywords = "PixoPlatform load game HMD"), Category = "Pixo Platform|HMD")
	static USaveGame* LoadGameFromSlot(const FString& SlotName, const int32 UserIndex);

	static bool SaveDataToSlot(const TArray<uint8>& InSaveData, const FString& SlotName, const int32 UserIndex);

	static bool LoadDataFromSlot(TArray<uint8>& OutSaveData, const FString& SlotName, const int32 UserIndex);
};
