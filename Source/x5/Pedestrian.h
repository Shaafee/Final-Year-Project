#pragma once

#include "CoreMinimal.h"
#include "PaperCharacter.h" 
#include "Pedestrian.generated.h"

class UTestActorDataAsset;

UCLASS(BlueprintType, Blueprintable)
class X5_API APedestrian : public APaperCharacter
{
    GENERATED_BODY()

public:
    APedestrian();

    // The Subsystem uses this to move the pixels
    UFUNCTION(BlueprintCallable, Category = "Pedestrian")
    float GetMoveSpeed() const { return MoveSpeed; }

    UFUNCTION(BlueprintCallable, Category = "Pedestrian")
    void InitializeFromData(UTestActorDataAsset* DataAsset);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
    float MoveSpeed;
};