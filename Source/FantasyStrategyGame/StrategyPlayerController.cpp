#include "StrategyPlayerController.h"
#include "TroopUnitActor.h"
#include "Engine/World.h"
#include "InputCoreTypes.h"

void AStrategyPlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = true;
    bEnableClickEvents = true;
    bEnableTouchEvents = true;
}

void AStrategyPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (!InputComponent) return;

    InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this,
        &AStrategyPlayerController::HandleMousePress);
    InputComponent->BindTouch(IE_Pressed, this,
        &AStrategyPlayerController::HandleTouchPress);
}

void AStrategyPlayerController::ClearSelection()
{
    if (SelectedUnit)
        SelectedUnit->SetSelected(false);
    SelectedUnit = nullptr;
}

void AStrategyPlayerController::HandleMousePress()
{
    FHitResult Hit;
    if (GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), true, Hit))
        ProcessWorldTap(Hit);
}

void AStrategyPlayerController::HandleTouchPress(ETouchIndex::Type Finger)
{
    FHitResult Hit;
    if (GetHitResultUnderFingerByChannel(Finger, ECC_Visibility, true, Hit))
        ProcessWorldTap(Hit);
}

void AStrategyPlayerController::ProcessWorldTap(const FHitResult& Hit)
{
    if (ATroopUnitActor* Unit = Cast<ATroopUnitActor>(Hit.GetActor()))
    {
        if (Unit->Team == EKingdomTeam::Blue && Unit->IsAlive())
        {
            if (SelectedUnit != Unit)
            {
                ClearSelection();
                SelectedUnit = Unit;
                SelectedUnit->SetSelected(true);
            }
            return;
        }
    }

    if (SelectedUnit && SelectedUnit->IsAlive())
    {
        SelectedUnit->SetMoveDestination(Hit.ImpactPoint);
    }
    else
    {
        ClearSelection();
    }
}
