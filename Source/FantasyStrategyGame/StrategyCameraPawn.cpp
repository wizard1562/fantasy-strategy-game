#include "StrategyCameraPawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Controller.h"

AStrategyCameraPawn::AStrategyCameraPawn()
{
    PrimaryActorTick.bCanEverTick = false;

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
