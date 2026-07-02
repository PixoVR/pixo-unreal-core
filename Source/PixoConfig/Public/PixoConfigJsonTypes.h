
#pragma once

#include "CoreMinimal.h"

#include "PixoJsonable.h"
#include "PixoConfigJsonTypes.generated.h"

USTRUCT(BlueprintType)
struct PIXOCONFIG_API FPRequestFailed : public FJsonable
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Failed Request")
	bool Error = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Failed Request")
	FString HttpCode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Failed Request")
	FString Message;

	FPRequestFailed()
	{
		// Create a default
		Error = true;
		HttpCode = TEXT("400");
		Message = TEXT("There is a server connection error. Please check that there is a valid URL being used or check if APEX is down.");
	}

	virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject) override
	{
		if (JObject->HasField("Error"))
			Error = JObject->GetBoolField("Error");

		if (JObject->HasField("HttpCode"))
			HttpCode = JObject->GetStringField("HttpCode");

		if (JObject->HasField("Message"))
			Message = JObject->GetStringField("Message");
	}
};

USTRUCT(BlueprintType)
struct PIXOCONFIG_API FPSessionData : public FPRequestFailed
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Session")
	int SessionId = -1;

	FPSessionData() : FPRequestFailed()
	{
	}

	virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject) override
	{
		FPRequestFailed::FromJsonObject(JObject);

		if (JObject->HasField("Data"))
		{
			const TSharedPtr<FJsonObject>& DataObject = JObject->GetObjectField("Data");
			if (DataObject->HasField("SessionId"))
			{
				SessionId = DataObject->GetIntegerField("SessionId");
			}
		}
	}
};

USTRUCT(BlueprintType)
struct PIXOCONFIG_API FPOrganization : public FJsonable
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Org")
	int ID = -1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Org")
	FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Org")
	FString Status;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Org")
	FString HubLogoLink;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Org")
	FString PrimaryColor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Org")
	FString SecondaryColor;

public:
	virtual ~FPOrganization() { }

	virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject) override
	{
		ID = JObject->GetIntegerField("ID");
		Name = JObject->GetStringField("Name");
		Status = JObject->GetStringField("Status");
		HubLogoLink = JObject->GetStringField("hubLogoLink");
		PrimaryColor = JObject->GetStringField("PrimaryColor");
		SecondaryColor = JObject->GetStringField("SecondaryColor");
	}

	virtual TSharedPtr<FJsonObject> ToJsonObject() const override
	{
		TSharedPtr<FJsonObject> Result(new FJsonObject);

		Result->SetNumberField("ID", ID);
		Result->SetStringField("Name", Name);
		Result->SetStringField("Status", Status);
		Result->SetStringField("HubLogoLink", HubLogoLink);
		Result->SetStringField("PrimaryColor", PrimaryColor);
		Result->SetStringField("SecondaryColor", SecondaryColor);

		return Result;
	}
};

USTRUCT(BlueprintType)
struct PIXOCONFIG_API FUserSessionData : public FJsonable
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	int ID = -1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	int OrgId = -1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	int OrgUnit = -1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	FString FirstName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	FString LastName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	FString Username;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	FString Email;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	FString Role;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|User Session Data")
	FPOrganization Organization;

public:
	virtual ~FUserSessionData() { }

	virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject) override
	{
		ID = JObject->GetIntegerField("ID");
		OrgId = JObject->GetIntegerField("OrgId");
		Username = JObject->GetStringField("username");
		Email = JObject->GetStringField("email");
		Role = JObject->GetStringField("role");

		if (JObject->HasField("token"))
		{
			FirstName = JObject->GetStringField("first");
			LastName = JObject->GetStringField("last");
		}
		else
		{
			FirstName = JObject->GetStringField("firstname");
			LastName = JObject->GetStringField("lastname");
		}

		if (JObject->HasField("OrgUnit"))
		{
			OrgUnit = JObject->GetIntegerField("OrgUnit");
		}
		else
		{
			OrgUnit = -1;
		}
		Organization.FromJsonObject(JObject->GetObjectField("Org"));
	}

	virtual TSharedPtr<FJsonObject> ToJsonObject() const override
	{
		TSharedPtr<FJsonObject> Result(new FJsonObject);

		Result->SetNumberField("ID", ID);
		Result->SetNumberField("OrgId", OrgId);
		if (OrgUnit >= 0)
		{
			Result->SetNumberField("OrgUnit", OrgUnit);
		}
		Result->SetStringField("First", FirstName);
		Result->SetStringField("Last", LastName);
		Result->SetStringField("Username", Username);
		Result->SetStringField("Email", Email);
		Result->SetObjectField("Org", Organization.ToJsonObject());

		return Result;
	}
};

USTRUCT(BlueprintType)
struct PIXOCONFIG_API FPLoginData : public FJsonable
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Login Data")
	FString Token;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|Login Data")
	FUserSessionData User;

	bool IsSet()
	{
		return (!Token.IsEmpty());
	}

	void Invalidate()
	{
		Token = TEXT("");
	}

	virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject) override
	{
		if (JObject->HasField("token"))
		{
			Token = JObject->GetStringField("token");
			User.FromJsonObject(JObject->GetObjectField("user"));
		}
		else
		{
			User.FromJsonObject(JObject->GetObjectField("user"));
			Token = JObject->GetObjectField("user")->GetStringField("token");
		}
	}
};

USTRUCT(BlueprintType)
struct PIXOCONFIG_API FPOneTimePasscode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|One Time Passcode")
	FString Code;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PixoVR|Platform|One Time Passcode")
	FDateTime ExpirationTime;
};