#include "TroopUnitActor.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "UObject/ConstructorHelpers.h"

ATroopUnitActor::ATroopUnitActor()
{
    PrimaryActorTick.bCanEverTick = true;
    CollisionRoot = CreateDefaultSubobject<UCapsuleComponent>(TEXT("UnitCollision"));
    SetRootComponent(CollisionRoot);
    CollisionRoot->InitCapsuleSize(48.0f, 110.0f);
    CollisionRoot->SetCollisionProfileName(TEXT("Pawn"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));
    if (SphereMesh.Succeeded())
    {
        Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ArmoredBody"));
        Body->SetupAttachment(CollisionRoot);
        Body->SetStaticMesh(SphereMesh.Object);
        Body->SetRelativeLocation(FVector(0,0,5));
        Body->SetRelativeScale3D(FVector(0.58f,0.48f,0.9f));
        Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Helmet"));
        Head->SetupAttachment(CollisionRoot);
        Head->SetStaticMesh(SphereMesh.Object);
        Head->SetRelativeLocation(FVector(0,0,105));
        Head->SetRelativeScale3D(FVector(0.34f,0.34f,0.34f));
        Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    if (CubeMesh.Succeeded())
    {
        Weapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sword"));
        Weapon->SetupAttachment(CollisionRoot);
        Weapon->SetStaticMesh(CubeMesh.Object);
        Weapon->SetRelativeLocation(FVector(48,0,48));
        Weapon->SetRelativeRotation(FRotator(0,0,18));
        Weapon->SetRelativeScale3D(FVector(0.12f,0.12f,0.85f));
        Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        HealthBarBack = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HealthBarBackground"));
        HealthBarBack->SetupAttachment(CollisionRoot);
        HealthBarBack->SetStaticMesh(CubeMesh.Object);
        HealthBarBack->SetRelativeLocation(FVector(0,0,150));
        HealthBarBack->SetRelativeScale3D(FVector(0.9f,0.09f,0.07f));
        HealthBarBack->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        HealthBarFill = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HealthBarFill"));
        HealthBarFill->SetupAttachment(CollisionRoot);
        HealthBarFill->SetStaticMesh(CubeMesh.Object);
        HealthBarFill->SetRelativeLocation(FVector(0,0,150));
        HealthBarFill->SetRelativeScale3D(FVector(0.86f,0.055f,0.045f));
        HealthBarFill->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    if (CubeMesh.Succeeded())
    {
        Shield = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WarriorShield"));
        Shield->SetupAttachment(CollisionRoot);
        Shield->SetStaticMesh(CubeMesh.Object);
        Shield->SetRelativeLocation(FVector(12,62,35));
        Shield->SetRelativeRotation(FRotator(0,0,12));
        Shield->SetRelativeScale3D(FVector(0.16f,0.55f,0.68f));
        Shield->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        LeftShoulder = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftShoulderArmor"));
        LeftShoulder->SetupAttachment(CollisionRoot);
        LeftShoulder->SetStaticMesh(CubeMesh.Object);
        LeftShoulder->SetRelativeLocation(FVector(0,-48,55));
        LeftShoulder->SetRelativeScale3D(FVector(0.38f,0.34f,0.24f));
        LeftShoulder->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        RightShoulder = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightShoulderArmor"));
        RightShoulder->SetupAttachment(CollisionRoot);
        RightShoulder->SetStaticMesh(CubeMesh.Object);
        RightShoulder->SetRelativeLocation(FVector(0,48,55));
        RightShoulder->SetRelativeScale3D(FVector(0.38f,0.34f,0.24f));
        RightShoulder->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    if (ConeMesh.Succeeded())
    {
        HelmetCrest = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HelmetCrest"));
        HelmetCrest->SetupAttachment(CollisionRoot);
        HelmetCrest->SetStaticMesh(ConeMesh.Object);
        HelmetCrest->SetRelativeLocation(FVector(-8,0,142));
        HelmetCrest->SetRelativeRotation(FRotator(180,0,0));
        HelmetCrest->SetRelativeScale3D(FVector(0.18f,0.18f,0.48f));
        HelmetCrest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    if (CylinderMesh.Succeeded())
    {
        SelectionRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SelectionRing"));
        SelectionRing->SetupAttachment(CollisionRoot);
        SelectionRing->SetStaticMesh(CylinderMesh.Object);
        SelectionRing->SetRelativeLocation(FVector(0,0,-100));
        SelectionRing->SetRelativeScale3D(FVector(0.95f,0.95f,0.025f));
        SelectionRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        SelectionRing->SetVisibility(false);
    }
}

void ATroopUnitActor::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
    UpdateTeamAppearance();
}

void ATroopUnitActor::SetTeam(EKingdomTeam NewTeam)
{
    Team = NewTeam;
    UpdateTeamAppearance();
}

void ATroopUnitActor::SetSelected(bool bSelected)
{
    if (SelectionRing)
        SelectionRing->SetVisibility(bSelected && IsAlive());
}

void ATroopUnitActor::SetMoveDestination(const FVector& Destination)
{
    MoveGoal = Destination;
    MoveGoal.Z = GetActorLocation().Z;
    bHasMoveGoal = true;
    CurrentTarget = nullptr;
}

void ATroopUnitActor::UpdateTeamAppearance()
{
    const FLinearColor Tint = Team == EKingdomTeam::Blue
        ? FLinearColor(0.035f, 0.22f, 0.85f, 1.0f)
        : FLinearColor(0.8f, 0.035f, 0.025f, 1.0f);
    for (UStaticMeshComponent* Part : {Body.Get(), Head.Get(), Weapon.Get(), Shield.Get(), LeftShoulder.Get(), RightShoulder.Get(), HelmetCrest.Get()})
    {
        if (!Part) continue;
        Part->SetVectorParameterValueOnMaterials(TEXT("BaseColor"), Tint);
        Part->SetVectorParameterValueOnMaterials(TEXT("Color"), Tint);
    }
}

void ATroopUnitActor::AcquireTarget()
{
    float BestDistanceSq = FMath::Square(2600.0f);
    ATroopUnitActor* Best = nullptr;
    for (TActorIterator<ATroopUnitActor> It(GetWorld()); It; ++It)
    {
        ATroopUnitActor* Candidate = *It;
        if (!Candidate || Candidate == this || !Candidate->IsAlive() || Candidate->Team == Team) continue;
        const float DistanceSq = FVector::DistSquared2D(GetActorLocation(), Candidate->GetActorLocation());
        if (DistanceSq < BestDistanceSq)
        {
            BestDistanceSq = DistanceSq;
            Best = Candidate;
        }
    }
    CurrentTarget = Best;
}

void ATroopUnitActor::ApplyDamage(float Amount)
{
    if (!IsAlive()) return;
    Health = FMath::Max(0.0f, Health - Amount);
    const float HealthRatio = MaxHealth > 0.0f ? Health / MaxHealth : 0.0f;
    if (HealthBarFill)
    {
        HealthBarFill->SetRelativeScale3D(FVector(0.86f * HealthRatio,0.055f,0.045f));
        HealthBarFill->SetRelativeLocation(FVector(-77.4f * (1.0f - HealthRatio),0,150));
    }
    if (Health <= 0.0f)
    {
        SetSelected(false);
        SetActorEnableCollision(false);
        SetLifeSpan(1.5f);
    }
}

void ATroopUnitActor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!IsAlive()) return;

    TargetScanTimer -= DeltaSeconds;
    if (TargetScanTimer <= 0.0f)
    {
        if (!CurrentTarget || !CurrentTarget->IsAlive())
            AcquireTarget();
        TargetScanTimer = 0.45f;
    }

    if (CurrentTarget && CurrentTarget->IsAlive())
    {
        const FVector ToTarget = CurrentTarget->GetActorLocation() - GetActorLocation();
        const float Distance = ToTarget.Size2D();
        if (Distance > AttackRange)
        {
            const FVector Direction = ToTarget.GetSafeNormal2D();
            AddActorWorldOffset(Direction * MoveSpeed * DeltaSeconds, true);
            SetActorRotation(FMath::RInterpTo(GetActorRotation(), Direction.Rotation(), DeltaSeconds, 7.0f));
        }
        else
        {
            AttackTimer -= DeltaSeconds;
            if (AttackTimer <= 0.0f)
            {
                CurrentTarget->ApplyDamage(AttackDamage);
                AttackTimer = 1.0f;
            }
        }
        return;
    }

    if (bHasMoveGoal)
    {
        const FVector ToGoal = MoveGoal - GetActorLocation();
        if (ToGoal.Size2D() < 45.0f)
        {
            bHasMoveGoal = false;
        }
        else
        {
            const FVector Direction = ToGoal.GetSafeNormal2D();
            AddActorWorldOffset(Direction * MoveSpeed * DeltaSeconds, true);
            SetActorRotation(FMath::RInterpTo(GetActorRotation(), Direction.Rotation(), DeltaSeconds, 6.0f));
        }
    }
}
