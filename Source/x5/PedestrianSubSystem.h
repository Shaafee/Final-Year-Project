#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PedestrianSubSystem.generated.h"

class APedestrian;
class UTestActorDataAsset;

UCLASS(BlueprintType, Blueprintable)
class X5_API UPedestrianSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    UFUNCTION(BlueprintCallable, Category = "Pedestrian|Logic")
    void InitializePool(TSubclassOf<APedestrian> PedestrianClass, int32 Size);

    UFUNCTION(BlueprintCallable, Category = "Pedestrian|Logic")
    void StartSpawning(float RightToLeftInterval, float LeftToRightInterval);

    // Path Vectors for both lanes
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pedestrian|Path")
    FVector RightSpawnPoint;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pedestrian|Path")
    FVector LeftDestinationPoint;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pedestrian|Path")
    FVector LeftSpawnPoint;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pedestrian|Path")
    FVector RightDestinationPoint;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pedestrian|DNA")
    TArray<UTestActorDataAsset*> RightToLeftDNA;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pedestrian|DNA")
    TArray<UTestActorDataAsset*> LeftToRightDNA;

private:
    // This is the function the linker was missing
    void DiscoverPedestrianAssets();
    
    void SpawnRightToLeft();
    void SpawnLeftToRight();
    
    void UpdatePedestrians(float DeltaTime);
    
    // Internal Pool Helpers
    APedestrian* GetPedestrianFromPool(TArray<APedestrian*>& TargetPool, TArray<APedestrian*>& TargetActiveList, TArray<UTestActorDataAsset*>& AllowedDNA);
    void ReturnToPool(APedestrian* Ped, TArray<APedestrian*>& TargetActiveList, TArray<APedestrian*>& TargetPool);

    UPROPERTY()
    TArray<UTestActorDataAsset*> AvailablePedestrianDNA;

    // Right-to-Left Lane (Standard)
    UPROPERTY()
    TArray<APedestrian*> InactivePool;
    UPROPERTY()
    TArray<APedestrian*> ActivePedestrians;

    // Left-to-Right Lane (Opposite)
    UPROPERTY()
    TArray<APedestrian*> LeftToRightPool;
    UPROPERTY()
    TArray<APedestrian*> ActiveLeftToRight;

    FTimerHandle RtoLSpawnTimerHandle;
    FTimerHandle LtoRSpawnTimerHandle;
    FTimerHandle StatUpdateTimerHandle;
};