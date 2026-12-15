#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "StrategyGameMode.generated.h"

UCLASS()
class FANTASYSTRATEGYGAME_API AStrategyGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AStrategyGameMode();
    virtual void StartPlay() override;
};
