// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Dom/JsonObject.h"
#include "PixoPlatformJSON.generated.h"

USTRUCT()
struct PIXOPLATFORMCORE_API FJsonable
{
	GENERATED_BODY()

	virtual ~FJsonable() { }

	virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject)
	{

	}

	virtual TSharedPtr<FJsonObject> ToJsonObject() const
	{
		return nullptr;
	}
};