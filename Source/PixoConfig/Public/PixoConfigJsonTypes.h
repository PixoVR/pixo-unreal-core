#pragma once

#include "CoreMinimal.h"
#include "PixoPlatformJSON.h"
#include "PPlatformCoreJsonTypes.generated.h"

USTRUCT(BlueprintType)
struct PIXOPLATFORMCORE_API FPRequestFailed : public FJsonable
{
    GENERATED_BODY()

    // TODO: Remove and replace with function that checks httpcode
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|Failed Request")
    bool Error;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|Failed Request")
    FString HttpCode;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|Failed Request")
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
struct PIXOPLATFORMCORE_API FPOrganization : public FJsonable
{
    GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|Apex Org")
        int ID;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|Apex Org")
        FString Name;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|Apex Org")
        FString Status;

public:
    virtual ~FPOrganization() { }

    virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject) override
    {
        ID = JObject->GetIntegerField("ID");
        Name = JObject->GetStringField("Name");
        Status = JObject->GetStringField("Status");
    }

    virtual TSharedPtr<FJsonObject> ToJsonObject() const override
    {
        TSharedPtr<FJsonObject> Result(new FJsonObject);

        Result->SetNumberField("ID", ID);
        Result->SetStringField("Name", Name);
        Result->SetStringField("Status", Status);

        return Result;
    }
};

USTRUCT(BlueprintType)
struct PIXOPLATFORMCORE_API FUserSessionData : public FJsonable
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|User Session Data")
    int ID;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|User Session Data")
    int OrgId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|User Session Data")
    int OrgUnit;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|User Session Data")
    FString FirstName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|User Session Data")
    FString LastName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|User Session Data")
    FString Email;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|User Session Data")
    FString SessionToken;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pixo Platform|User Session Data")
    FPOrganization Organization;

public:
    virtual ~FUserSessionData() { }

    bool IsSet()
    {
        return (!SessionToken.IsEmpty());
    }

    void Invalidate()
    {
        SessionToken = TEXT("");
    }

    virtual void FromJsonObject(const TSharedPtr<FJsonObject>& JObject) override
    {
        ID = JObject->GetIntegerField("ID");
        OrgId = JObject->GetIntegerField("OrgId");
        if (JObject->HasField("OrgUnit"))
        {
            OrgUnit = JObject->GetIntegerField("OrgUnit");
        }
        else
        {
            OrgUnit = -1;
        }
        FirstName = JObject->GetStringField("First");
        LastName = JObject->GetStringField("Last");
        Email = JObject->GetStringField("Email");
        SessionToken = JObject->GetStringField("Token");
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
        Result->SetStringField("Email", Email);
        Result->SetStringField("Token", SessionToken);
        Result->SetObjectField("Org", Organization.ToJsonObject());

        return Result;
    }
};