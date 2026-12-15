#include "StrategyGameMode.h"
#include "StrategyCameraPawn.h"
#include "StrategyPlayerController.h"
#include "KingdomEnvironmentActor.h"
#include "TroopUnitActor.h"
#include "Engine/World.h"

AStrategyGameMode::AStrategyGameMode()
{
    DefaultPawnClass = AStrategyCameraPawn::StaticClass();
    PlayerControllerClass = AStrategyPlayerController::StaticClass();
}

void AStrategyGameMode::StartPlay()
{
    Super::StartPlay();
    UWorld* World = GetWorld();
    if (!World) return;

    World->SpawnActor<AKingdomEnvironmentActor>(
        AKingdomEnvironmentActor::StaticClass(),
        FVector::ZeroVector,
        FRotator::ZeroRotator);

    const FVector BlueStarts[] = {
        FVector(-420,-1250,145), FVector(0,-1450,145), FVector(420,-1250,145),
        FVector(-760,-1650,145), FVector(760,-1650,145)
    };
    const FVector RedStarts[] = {
        FVector(-420,1550,145), FVector(0,1750,145), FVector(420,1550,145),
        FVector(-760,1950,145), FVector(760,1950,145)
    };

    for (const FVector& Location : BlueStarts)
    {
        if (ATroopUnitActor* Unit = World->SpawnActor<ATroopUnitActor>(
            ATroopUnitActor::StaticClass(), Location, FRotator::ZeroRotator))
            Unit->SetTeam(EKingdomTeam::Blue);
    }

    for (const FVector& Location : RedStarts)
    {
        if (ATroopUnitActor* Unit = World->SpawnActor<ATroopUnitActor>(
            ATroopUnitActor::StaticClass(), Location, FRotator::ZeroRotator))
            Unit->SetTeam(EKingdomTeam::Red);
    }
}
