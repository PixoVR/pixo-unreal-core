// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"

#include "PixoJsonable.h"

#include "PixoBlueprintLibrary.generated.h"

USTRUCT(BlueprintType)
struct FPixoLogin : public FJsonable
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString Username = "";

	UPROPERTY(BlueprintReadOnly)
	FString Password = "";

	virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject) override
	{
		Username = JObject->GetStringField("username");
		Password = JObject->GetStringField("password");
	}

	virtual TSharedPtr<FJsonObject> ToJsonObject() const override
	{
		TSharedPtr<FJsonObject> Result(new FJsonObject);

		Result->SetStringField("username", Username);
		Result->SetStringField("password", Password);

		return Result;
	}
};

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
UCLASS(BlueprintType)
class UPixoBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_UCLASS_BODY()

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Execute Sample function", Keywords = "PixoPlatform sample test testing"), Category = "PixoVR")
	static float PixoPlatformSampleFunction(float Param);
	
	/**
	 * Function for comparison string version, like "1.01.00" and "1.00.06". Returns true if first version is bigger or equal
	 * @param VersionStringA First version
	 * @param VersionStringB Second version
	 * @return True if first version is bigger or equal
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (DisplayName = "Compare Version Strings"), Category = "PixoVR")
	static bool CompareVersionStrings(const FString& VersionStringA, const FString& VersionStringB);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Extra", meta = (WorldContext = "WorldContextObject"))
	static bool SaveLogin(UObject* WorldContextObject, const FString& LoginFileName, const FString& Username, const FString& Password);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Extra", meta = (WorldContext = "WorldContextObject"))
	static FPixoLogin LoadLogin(UObject* WorldContextObject, const FString& LoginFileName);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Extra", meta = (WorldContext = "WorldContextObject"))
	static FString GetFileContent(UObject* WorldContextObject, const FString& FileName);

};