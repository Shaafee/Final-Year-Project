#include "MyPatrolActor.h"
#include "Components/CapsuleComponent.h"
#include "PaperFlipbookComponent.h" // Added to define UPaperFlipbookComponent structure

AMyPatrolActor::AMyPatrolActor()
{
    PrimaryActorTick.bCanEverTick = true;

    // Default movement parameters
    Speed = 300.0f;
    TargetTolerance = 10.0f;
    PointA = FVector(0.0f, 0.0f, 0.0f);
    PointB = FVector(500.0f, 0.0f, 0.0f);
    
    // Default sine wave parameters
    BobbingSpeed = 2.0f;
    BobbingHeight = 15.0f;

    // Adjust the sprite mesh component offset so it sits properly inside the root capsule
    if (GetSprite())
    {
        GetSprite()->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
    }
}

void AMyPatrolActor::BeginPlay()
{
    Super::BeginPlay();
    
    // Set initial position at the start of the patrol route
    SetActorLocation(PointA);
}

void AMyPatrolActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    FVector CurrentLocation = GetActorLocation();
    
    // 1. Linearly move forward along the water surface toward PointB
    FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, PointB, DeltaTime, Speed);
    
    // 2. Calculate smooth vertical wave movement using running game time
    float RunningTime = GetWorld()->GetTimeSeconds();
    float SineOffset = FMath::Sin(RunningTime * BobbingSpeed) * BobbingHeight;
    
    // 3. Anchor the vertical movement directly to your starting baseline height (PointA.Z)
    NewLocation.Z = PointA.Z + SineOffset;

    // 4. Update the actor's position in the world
    SetActorLocation(NewLocation);

    // 5. Check if the boat reached PointB, then snap back to restart the loop
    if (FVector::Dist(NewLocation, PointB) <= TargetTolerance)
    {
        SetActorLocation(PointA);
    }
}