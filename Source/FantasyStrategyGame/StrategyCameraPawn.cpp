#include "StrategyCameraPawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"

AStrategyCameraPawn::AStrategyCameraPawn()
{
    PrimaryActorTick.bCanEverTick = true;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(SceneRoot);
    SpringArm->TargetArmLength = 2200.0f;
    SpringArm->SetRelativeRotation(FRotator(-58.0f, 0.0f, 0.0f));
    SpringArm->bDoCollisionTest = true;
    SpringArm->bEnableCameraLag = true;
    SpringArm->CameraLagSpeed = 8.0f;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("StrategyCamera"));
    Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void AStrategyCameraPawn::BeginPlay()
{
    Super::BeginPlay();
}


void AStrategyCameraPawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC) return;

    float X1 = 0.0f, Y1 = 0.0f, X2 = 0.0f, Y2 = 0.0f;
    bool bTouch1 = false, bTouch2 = false;
    PC->GetInputTouchState(ETouchIndex::Touch1, X1, Y1, bTouch1);
    PC->GetInputTouchState(ETouchIndex::Touch2, X2, Y2, bTouch2);

    const FVector2D Touch1(X1, Y1);
    const FVector2D Touch2(X2, Y2);

    if (bTouch1 && bTouch2)
    {
        if (bHadTwoTouches)
        {
            const float OldDistance = FVector2D::Distance(PreviousTouch1, PreviousTouch2);
            const float NewDistance = FVector2D::Distance(Touch1, Touch2);
            SpringArm->TargetArmLength = FMath::Clamp(
                SpringArm->TargetArmLength - (NewDistance - OldDistance) * 1.5f,
                MinZoom, MaxZoom);
        }
        PreviousTouch1 = Touch1;
        PreviousTouch2 = Touch2;
        bHadTwoTouches = true;
        bHadTouch1 = false;
    }
    else if (bTouch1)
    {
        if (bHadTouch1)
        {
            const FVector2D Delta = Touch1 - PreviousTouch1;
            const FRotator YawRotation(0.0f, GetActorRotation().Yaw, 0.0f);
            const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
            const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
            const float Scale = SpringArm->TargetArmLength * 0.0008f;
            AddActorWorldOffset((-Right * Delta.X + Forward * Delta.Y) * Scale, true);
        }
        PreviousTouch1 = Touch1;
        bHadTouch1 = true;
        bHadTwoTouches = false;
    }
    else
    {
        bHadTouch1 = false;
        bHadTwoTouches = false;
    }
}

void AStrategyCameraPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AStrategyCameraPawn::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AStrategyCameraPawn::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("ZoomCamera"), this, &AStrategyCameraPawn::Zoom);
}

void AStrategyCameraPawn::MoveForward(float Value)
{
    if (FMath::IsNearlyZero(Value)) return;
    const FVector Forward = FRotationMatrix(FRotator(0.0f, Controller ? Controller->GetControlRotation().Yaw : 0.0f, 0.0f)).GetUnitAxis(EAxis::X);
    AddActorWorldOffset(Forward * Value * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
}

void AStrategyCameraPawn::MoveRight(float Value)
{
    if (FMath::IsNearlyZero(Value)) return;
    const FVector Right = FRotationMatrix(FRotator(0.0f, Controller ? Controller->GetControlRotation().Yaw : 0.0f, 0.0f)).GetUnitAxis(EAxis::Y);
    AddActorWorldOffset(Right * Value * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
}

void AStrategyCameraPawn::Zoom(float Value)
{
    if (FMath::IsNearlyZero(Value)) return;
    SpringArm->TargetArmLength = FMath::Clamp(
        SpringArm->TargetArmLength - Value * ZoomSpeed,
        MinZoom,
        MaxZoom);
}
