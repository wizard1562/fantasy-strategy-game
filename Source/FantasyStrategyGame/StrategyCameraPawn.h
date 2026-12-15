#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "StrategyCameraPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class FANTASYSTRATEGYGAME_API AStrategyCameraPawn : public APawn
{
    GENERATED_BODY()

public:
    AStrategyCameraPawn();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Zoom(float Value);

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> SpringArm;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> Camera;

    UPROPERTY(EditAnywhere, Category="Camera|Movement")
    float MoveSpeed = 1800.0f;

    UPROPERTY(EditAnywhere, Category="Camera|Movement")
    float ZoomSpeed = 250.0f;

    UPROPERTY(EditAnywhere, Category="Camera|Movement")
    float MinZoom = 900.0f;

    UPROPERTY(EditAnywhere, Category="Camera|Movement")
    float MaxZoom = 3200.0f;

    FVector2D PreviousTouch1 = FVector2D::ZeroVector;
    FVector2D PreviousTouch2 = FVector2D::ZeroVector;
    bool bHadTouch1 = false;
    bool bHadTwoTouches = false;
};
