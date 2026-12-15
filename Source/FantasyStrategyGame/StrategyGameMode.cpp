#include "StrategyGameMode.h"
#include "StrategyCameraPawn.h"
#include "KingdomEnvironmentActor.h"
#include "Engine/World.h"

void AStrategyGameMode::StartPlay()\n{\n    Super::StartPlay();\n    if (UWorld* World = GetWorld())\n    {\n        World->SpawnActor<AKingdomEnvironmentActor>(AKingdomEnvironmentActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);\n    }\n}\n\nAStrategyGameMode::AStrategyGameMode()
{
    DefaultPawnClass = AStrategyCameraPawn::StaticClass();
}
