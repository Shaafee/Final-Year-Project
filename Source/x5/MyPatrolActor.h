#pragma once

#include "CoreMinimal.h"
#include "PaperZDCharacter.h"
#include "MyPatrolActor.generated.h"

UCLASS()
class X5_API AMyPatrolActor : public APaperZDCharacter
{
    GENERATED_BODY()

public:
    AMyPatrolActor();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol Setup", meta = (MakeEditWidget = true))
    FVector PointA;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol Setup", meta = (MakeEditWidget = true))
    FVector PointB;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol Setup")
    float Speed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol Setup")
    float TargetTolerance;
};