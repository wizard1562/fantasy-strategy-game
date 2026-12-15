#include "StrategyGameMode.h"
#include "StrategyCameraPawn.h"

AStrategyGameMode::AStrategyGameMode()
{
    DefaultPawnClass = AStrategyCameraPawn::StaticClass();
}
