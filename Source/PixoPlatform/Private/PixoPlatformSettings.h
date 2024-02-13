// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PixoPlatformSettings.generated.h"

UENUM(BlueprintType)
enum class ESpecialConfigHeadsetType : uint8
{
	None = 0 UMETA(DisplayName = "None"),
	HTCFocus UMETA(DisplayName = "HTC Focus"),
	Pico UMETA(DisplayName = "Pico")
};

UCLASS(Config = Game, DefaultConfig)
class UPixoPlatformSettings : public UObject
{
	GENERATED_UCLASS_BODY()

public:

	UPROPERTY(Config, EditAnywhere, Category = "Pixo Platform", Meta = (DisplayName = "Headset Type", ToolTip = "The target headset that is configured for special permissions. Changes what additional platform libraries get compiled."))
	ESpecialConfigHeadsetType HeadsetType;
};