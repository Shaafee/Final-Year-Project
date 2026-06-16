#include "PedestrianSubSystem.h"
#include "Pedestrian.h"
#include "TestActorDataAsset.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "TimerManager.h"

void UPedestrianSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    // Automatically find all DNA assets in the project as a global fallback
    DiscoverPedestrianAssets();
}

void UPedestrianSubsystem::DiscoverPedestrianAssets()
{
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    
    // Preferred UE 5.1 asset pathing
    FTopLevelAssetPath AssetPath = UTestActorDataAsset::StaticClass()->GetClassPathName();
    AssetRegistryModule.Get().GetAssetsByClass(AssetPath, AssetDataList);

    for (const FAssetData& AssetData : AssetDataList)
    {
        if (UTestActorDataAsset* LoadedData = Cast<UTestActorDataAsset>(AssetData.GetAsset()))
        {
            AvailablePedestrianDNA.Add(LoadedData);
        }
    }
}

void UPedestrianSubsystem::InitializePool(TSubclassOf<APedestrian> PedestrianClass, int32 Size)
{
    UWorld* World = GetWorld();
    if (!World || !PedestrianClass) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    for (int32 i = 0; i < Size; i++)
    {
        // Pool 1: Right-to-Left
        APedestrian* PedRtoL = World->SpawnActor<APedestrian>(PedestrianClass, RightSpawnPoint, FRotator::ZeroRotator, SpawnParams);
        if (PedRtoL)
        {
            PedRtoL->SetActorHiddenInGame(true);
            PedRtoL->SetActorEnableCollision(false);
            InactivePool.Add(PedRtoL);
        }

        // Pool 2: Left-to-Right
        APedestrian* PedLtoR = World->SpawnActor<APedestrian>(PedestrianClass, LeftSpawnPoint, FRotator::ZeroRotator, SpawnParams);
        if (PedLtoR)
        {
            PedLtoR->SetActorHiddenInGame(true);
            PedLtoR->SetActorEnableCollision(false);
            LeftToRightPool.Add(PedLtoR);
        }
    }
}

void UPedestrianSubsystem::StartSpawning(float RightToLeftInterval, float LeftToRightInterval)
{
    UWorld* World = GetWorld();
    if (!World) return;

    // Lanes have separate timer handles to allow for different density controls
    World->GetTimerManager().SetTimer(RtoLSpawnTimerHandle, this, &UPedestrianSubsystem::SpawnRightToLeft, RightToLeftInterval, true);
    World->GetTimerManager().SetTimer(LtoRSpawnTimerHandle, this, &UPedestrianSubsystem::SpawnLeftToRight, LeftToRightInterval, true);
    
    // Unified movement update for high performance
    World->GetTimerManager().SetTimer(StatUpdateTimerHandle, FTimerDelegate::CreateUObject(this, &UPedestrianSubsystem::UpdatePedestrians, 0.016f), 0.016f, true);
}

void UPedestrianSubsystem::SpawnRightToLeft()
{
    // Pass the RightToLeftDNA list specifically
    APedestrian* Ped = GetPedestrianFromPool(InactivePool, ActivePedestrians, RightToLeftDNA);
    if (Ped)
    {
        Ped->SetActorLocation(RightSpawnPoint);
        FVector Direction = (LeftDestinationPoint - RightSpawnPoint).GetSafeNormal();
        Ped->SetActorRotation(Direction.Rotation());
    }
}

void UPedestrianSubsystem::SpawnLeftToRight()
{
    // Pass the LeftToRightDNA list specifically
    APedestrian* Ped = GetPedestrianFromPool(LeftToRightPool, ActiveLeftToRight, LeftToRightDNA);
    if (Ped)
    {
        Ped->SetActorLocation(LeftSpawnPoint);
        FVector Direction = (RightDestinationPoint - LeftSpawnPoint).GetSafeNormal();
        Ped->SetActorRotation(Direction.Rotation());
    }
}

void UPedestrianSubsystem::UpdatePedestrians(float DeltaTime)
{
    // Update Lane 1 (Right to Left)
    for (int32 i = ActivePedestrians.Num() - 1; i >= 0; i--)
    {
        APedestrian* Ped = ActivePedestrians[i];
        if (IsValid(Ped))
        {
            FVector NewLoc = Ped->GetActorLocation() + (Ped->GetActorForwardVector() * Ped->GetMoveSpeed() * DeltaTime);
            Ped->SetActorLocation(NewLoc);
            if (FVector::Dist(NewLoc, LeftDestinationPoint) < 150.f)
            {
                ReturnToPool(Ped, ActivePedestrians, InactivePool);
            }
        }
    }

    // Update Lane 2 (Left to Right)
    for (int32 i = ActiveLeftToRight.Num() - 1; i >= 0; i--)
    {
        APedestrian* Ped = ActiveLeftToRight[i];
        if (IsValid(Ped))
        {
            FVector NewLoc = Ped->GetActorLocation() + (Ped->GetActorForwardVector() * Ped->GetMoveSpeed() * DeltaTime);
            Ped->SetActorLocation(NewLoc);
            if (FVector::Dist(NewLoc, RightDestinationPoint) < 150.f)
            {
                ReturnToPool(Ped, ActiveLeftToRight, LeftToRightPool);
            }
        }
    }
}

// Updated Helper: Accepts a specific "AllowedDNA" list from the caller
APedestrian* UPedestrianSubsystem::GetPedestrianFromPool(TArray<APedestrian*>& TargetPool, TArray<APedestrian*>& TargetActiveList, TArray<UTestActorDataAsset*>& AllowedDNA)
{
    if (TargetPool.Num() == 0) return nullptr;

    APedestrian* Ped = TargetPool.Pop();
    if (Ped)
    {
        // 1. Priority: Pick from the lane-specific DNA assigned in Blueprint
        if (AllowedDNA.Num() > 0)
        {
            int32 Index = FMath::RandRange(0, AllowedDNA.Num() - 1);
            Ped->InitializeFromData(AllowedDNA[Index]);
        }
        // 2. Fallback: Pick from the global discovery list if the lane list is empty
        else if (AvailablePedestrianDNA.Num() > 0)
        {
            int32 Index = FMath::RandRange(0, AvailablePedestrianDNA.Num() - 1);
            Ped->InitializeFromData(AvailablePedestrianDNA[Index]);
        }

        TargetActiveList.Add(Ped);
        Ped->SetActorHiddenInGame(false);
        Ped->SetActorEnableCollision(true);
        return Ped;
    }
    return nullptr;
}

void UPedestrianSubsystem::ReturnToPool(APedestrian* Ped, TArray<APedestrian*>& TargetActiveList, TArray<APedestrian*>& TargetPool)
{
    if (!Ped) return;
    TargetActiveList.Remove(Ped);
    Ped->SetActorHiddenInGame(true);
    Ped->SetActorEnableCollision(false);
    Ped->SetActorLocation(FVector(0, 0, -5000)); // Deep storage
    TargetPool.Add(Ped);
}