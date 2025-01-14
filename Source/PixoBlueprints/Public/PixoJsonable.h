
#pragma once

#include "CoreMinimal.h"
#include "Dom/JsonObject.h"

#include "PixoJsonable.generated.h"

USTRUCT()
struct PIXOBLUEPRINTS_API FJsonable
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
