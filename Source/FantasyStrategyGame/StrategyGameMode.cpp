#include "StrategyGameMode.h"
#include "StrategyCameraPawn.h"
#include "KingdomEnvironmentActor.h"
#include "TroopUnitActor.h"
#include "Engine/World.h"

AStrategyGameMode::AStrategyGameMode()
{
    DefaultPawnClass = AStrategyCameraPawn::StaticClass();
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
        FVector(-420,-1250,0), FVector(0,-1450,0), FVector(420,-1250,0),
        FVector(-760,-1650,0), FVector(760,-1650,0)
    };
    const FVector RedStarts[] = {
        FVector(-420,1550,0), FVector(0,1750,0), FVector(420,1550,0),
        FVector(-760,1950,0), FVector(760,1950,0)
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
