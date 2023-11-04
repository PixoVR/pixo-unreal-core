
#pragma once

#include "CoreMinimal.h"
#include "Dom/JsonObject.h"

#include "PixoConfigJSON.generated.h"

USTRUCT()
struct PIXOCONFIG_API FJsonable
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
