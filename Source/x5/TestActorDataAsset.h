#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TestActorDataAsset.generated.h"

class UPaperZDAnimSequence;

UCLASS(BlueprintType)
class X5_API UTestActorDataAsset : public UDataAsset
{
    GENERATED_BODY()

public:
    UTestActorDataAsset();

    UPROPERTY(EditAnywhere, Category = "Visuals")
    UPaperZDAnimSequence* WalkAnimation;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float BaseSpeed;

    UPROPERTY(EditAnywhere, Category = "Movement", meta = (ClampMin = "0.8", ClampMax = "1.5"))
    float SpeedMultiplier;

    UPROPERTY(EditAnywhere, Category = "Visuals")
    FLinearColor SpriteTint;
};