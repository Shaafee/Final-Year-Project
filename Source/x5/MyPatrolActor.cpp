#include "MyPatrolActor.h"

AMyPatrolActor::AMyPatrolActor()
{
    PrimaryActorTick.bCanEverTick = true;
    Speed = 300.0f;
    TargetTolerance = 10.0f;
    PointA = FVector(0.0f, 0.0f, 0.0f);
    PointB = FVector(500.0f, 0.0f, 0.0f);
}

void AMyPatrolActor::BeginPlay()
{
    Super::BeginPlay();
    
    // Convert local points to world coordinates
    PointA = GetActorTransform().TransformPosition(PointA);
    PointB = GetActorTransform().TransformPosition(PointB);
    
    SetActorLocation(PointA);
}

void AMyPatrolActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    FVector CurrentLocation = GetActorLocation();
    
    // Move from current location toward Point B
   FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, PointB, DeltaTime, Speed);
    SetActorLocation(NewLocation);

    // If we've reached Point B, snap back to Point A
    if (FVector::Dist(NewLocation, PointB) <= TargetTolerance)
    {
        SetActorLocation(PointA);
    }
}