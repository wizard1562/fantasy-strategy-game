#include "StrategyGameMode.h"
#include "StrategyCameraPawn.h"
#include "KingdomEnvironmentActor.h"
#include "Engine/World.h"

AStrategyGameMode::AStrategyGameMode()
{
    DefaultPawnClass = AStrategyCameraPawn::StaticClass();
}

void AStrategyGameMode::StartPlay()
{
    Super::StartPlay();
    if (UWorld* World = GetWorld())
    {
        World->SpawnActor<AKingdomEnvironmentActor>(
            AKingdomEnvironmentActor::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator);
    }
}
