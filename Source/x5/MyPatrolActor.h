#pragma once

#include "CoreMinimal.h"
#include "PaperZDCharacter.h"
#include "MyPatrolActor.generated.h"

UCLASS(Blueprintable)
class X5_API AMyPatrolActor : public APaperZDCharacter
{
    GENERATED_BODY()

public:
    AMyPatrolActor();

protected:
    virtual void BeginPlay() override;

public:    
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float Speed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float TargetTolerance = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    FVector PointA;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    FVector PointB;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float BobbingSpeed = 2.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float BobbingHeight = 15.0f;
};