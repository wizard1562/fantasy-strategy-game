#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "StrategyPlayerController.generated.h"

class ATroopUnitActor;

UCLASS()
class FANTASYSTRATEGYGAME_API AStrategyPlayerController : public APlayerController
{
    GENERATED_BODY()

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

private:
    void HandleMousePress();
    void HandleTouchPress(ETouchIndex::Type Finger);
    void ProcessWorldTap(const FHitResult& Hit);
    void ClearSelection();

    UPROPERTY()
    TObjectPtr<ATroopUnitActor> SelectedUnit;
};
