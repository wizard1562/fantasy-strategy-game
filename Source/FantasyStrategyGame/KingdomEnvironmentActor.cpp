#include "KingdomEnvironmentActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "UObject/ConstructorHelpers.h"

AKingdomEnvironmentActor::AKingdomEnvironmentActor()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);

    SunLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("FantasySun"));
    SunLight->SetupAttachment(SceneRoot);
    SunLight->SetRelativeRotation(FRotator(-32.0f, -35.0f, 0.0f));
    SunLight->Intensity = 8.0f;
    SunLight->bCastShadows = true;

    AmbientLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("AmbientSky"));
    AmbientLight->SetupAttachment(SceneRoot);
    AmbientLight->SourceType = ESkyLightSourceType::SLS_CapturedScene;
    AmbientLight->Intensity = 0.8f;
    AmbientLight->bRealTimeCapture = false;

    AtmosphereFog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("KingdomMist"));
    AtmosphereFog->SetupAttachment(SceneRoot);
    AtmosphereFog->FogDensity = 0.012f;
    AtmosphereFog->FogHeightFalloff = 0.22f;
    AtmosphereFog->StartDistance = 1800.0f;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeAsset(TEXT("/Engine/BasicShapes/Cone.Cone"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    if (CubeAsset.Succeeded() && CylinderAsset.Succeeded() && ConeAsset.Succeeded() && SphereAsset.Succeeded())
    {
        AddShape(CubeAsset.Object, TEXT("KingdomGround"), FVector(0,0,-180), FVector(65,65,2));
        AddShape(CubeAsset.Object, TEXT("CastleHill"), FVector(0,0,-30), FVector(18,16,1.8f));
        BuildCastle(CubeAsset.Object, CylinderAsset.Object, ConeAsset.Object);
        BuildForest(CylinderAsset.Object, ConeAsset.Object, SphereAsset.Object);
        BuildMountains(SphereAsset.Object, ConeAsset.Object);
    }
}

UStaticMeshComponent* AKingdomEnvironmentActor::AddShape(UStaticMesh* Mesh, const TCHAR* Name,
    const FVector& Location, const FVector& Scale, const FRotator& Rotation)
{
    if (!Mesh) return nullptr;
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this, FName(Name));
    Part->SetupAttachment(SceneRoot);
    Part->SetStaticMesh(Mesh);
    Part->SetRelativeLocation(Location);
    Part->SetRelativeRotation(Rotation);
    Part->SetRelativeScale3D(Scale);
    Part->SetMobility(EComponentMobility::Static);
    Part->SetCollisionProfileName(TEXT("BlockAll"));
    Part->RegisterComponent();
    return Part;
}

void AKingdomEnvironmentActor::BuildCastle(UStaticMesh* Cube, UStaticMesh* Cylinder, UStaticMesh* Cone)
{
    // Central keep and raised stone courtyard.
    AddShape(Cube, TEXT("CastleKeep"), FVector(0,0,165), FVector(4.2f,4.2f,3.9f));
    AddShape(Cube, TEXT("KeepUpperHall"), FVector(0,0,435), FVector(3.2f,3.2f,1.7f));
    AddShape(Cone, TEXT("KeepRoof"), FVector(0,0,650), FVector(4.0f,4.0f,2.4f));

    // Four round corner towers, each with a pointed roof.
    const FVector TowerSpots[] = {
        FVector(-620,-520,130), FVector(620,-520,130),
        FVector(-620,520,130), FVector(620,520,130)
    };
    for (int32 i=0; i<4; ++i)
    {
        AddShape(Cylinder, *FString::Printf(TEXT("CastleTower_%d"),i), TowerSpots[i], FVector(1.45f,1.45f,3.2f));
        FVector Roof = TowerSpots[i] + FVector(0,0,350);
        AddShape(Cone, *FString::Printf(TEXT("TowerRoof_%d"),i), Roof, FVector(1.8f,1.8f,1.65f));
    }

    // Curtain walls enclosing the keep.
    AddShape(Cube, TEXT("NorthWall"), FVector(0,520,95), FVector(13,0.8f,1.8f));
    AddShape(Cube, TEXT("SouthWall"), FVector(0,-520,95), FVector(13,0.8f,1.8f));
    AddShape(Cube, TEXT("EastWall"), FVector(620,0,95), FVector(0.8f,11,1.8f));
    AddShape(Cube, TEXT("WestWall"), FVector(-620,0,95), FVector(0.8f,11,1.8f));
    AddShape(Cube, TEXT("Gatehouse"), FVector(0,-520,210), FVector(2.6f,1.1f,2.7f));
    AddShape(Cube, TEXT("GateOpening"), FVector(0,-590,50), FVector(1.25f,0.18f,1.35f));

    // Entrance road leading down from the gate.
    AddShape(Cube, TEXT("CastleRoad"), FVector(0,-1550,-65), FVector(2.4f,8.5f,0.12f));
}

void AKingdomEnvironmentActor::BuildForest(UStaticMesh* Cylinder, UStaticMesh* Cone, UStaticMesh* Sphere)
{
    // Repeated low-cost primitive trees around the outer valley.
    const FVector Trees[] = {
        FVector(-1900,-900,-80), FVector(-2200,-200,-80), FVector(-1800,700,-80),
        FVector(1900,-800,-80), FVector(2200,100,-80), FVector(1800,900,-80),
        FVector(-900,1900,-80), FVector(0,2200,-80), FVector(900,1900,-80),
        FVector(-2600,1200,-80), FVector(2600,1300,-80), FVector(2800,-1100,-80),
        FVector(-2800,-1300,-80), FVector(1300,-2200,-80), FVector(-1300,-2200,-80)
    };
    for (int32 i=0; i<UE_ARRAY_COUNT(Trees); ++i)
    {
        const FVector P = Trees[i];
        const float Height = 2.0f + (i % 4) * 0.35f;
        AddShape(Cylinder, *FString::Printf(TEXT("PineTrunk_%d"),i), P + FVector(0,0,100), FVector(0.22f,0.22f,Height));
        AddShape(Cone, *FString::Printf(TEXT("PineCanopy_%d"),i), P + FVector(0,0,320), FVector(1.0f,1.0f,Height));
        if (i % 3 == 0)
            AddShape(Sphere, *FString::Printf(TEXT("Boulder_%d"),i), P + FVector(150,80,15), FVector(1.2f,0.9f,0.7f));
    }
}

void AKingdomEnvironmentActor::BuildMountains(UStaticMesh* Sphere, UStaticMesh* Cone)
{
    const FVector Peaks[] = {
        FVector(-4200,1000,-20), FVector(-3600,2600,-20), FVector(4000,1700,-20),
        FVector(3500,-2200,-20), FVector(-3900,-2400,-20)
    };
    for (int32 i=0; i<UE_ARRAY_COUNT(Peaks); ++i)
    {
        const float S = 10.0f + (i % 3) * 2.0f;
        AddShape(Sphere, *FString::Printf(TEXT("DistantMountain_%d"),i), Peaks[i], FVector(S,S, S*0.7f));
        AddShape(Cone, *FString::Printf(TEXT("MountainPeak_%d"),i), Peaks[i] + FVector(0,0,520), FVector(S*0.55f,S*0.55f,S*0.75f));
    }
}
