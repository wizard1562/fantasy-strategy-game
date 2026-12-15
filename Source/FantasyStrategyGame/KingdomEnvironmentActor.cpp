#include "KingdomEnvironmentActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/PointLightComponent.h"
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
    AtmosphereFog->FogDensity = 0.009f;
    AtmosphereFog->FogHeightFalloff = 0.22f;
    AtmosphereFog->StartDistance = 1600.0f;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeAsset(TEXT("/Engine/BasicShapes/Cone.Cone"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    if (CubeAsset.Succeeded() && CylinderAsset.Succeeded() && ConeAsset.Succeeded() && SphereAsset.Succeeded())
    {
        AddShape(CubeAsset.Object, TEXT("KingdomGround"), FVector(0,0,-180), FVector(65,65,2));
        AddShape(CubeAsset.Object, TEXT("CastleHill"), FVector(0,0,-30), FVector(18,16,1.8f));
        BuildCastle(CubeAsset.Object, CylinderAsset.Object, ConeAsset.Object, SphereAsset.Object);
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

void AKingdomEnvironmentActor::AddTorch(UStaticMesh* Cylinder, UStaticMesh* Sphere, const TCHAR* Name, const FVector& Location)
{
    AddShape(Cylinder, *FString::Printf(TEXT("%s_Pole"), Name), Location + FVector(0,0,70), FVector(0.10f,0.10f,1.15f));
    AddShape(Sphere, *FString::Printf(TEXT("%s_Flame"), Name), Location + FVector(0,0,155), FVector(0.20f,0.20f,0.30f));

    UPointLightComponent* FlameLight = NewObject<UPointLightComponent>(this, FName(*FString::Printf(TEXT("%s_Light"), Name)));
    FlameLight->SetupAttachment(SceneRoot);
    FlameLight->SetRelativeLocation(Location + FVector(0,0,160));
    FlameLight->SetMobility(EComponentMobility::Movable);
    FlameLight->SetIntensity(1800.0f);
    FlameLight->SetLightColor(FLinearColor(1.0f,0.42f,0.12f));
    FlameLight->SetAttenuationRadius(950.0f);
    FlameLight->SetCastShadows(false);
    FlameLight->RegisterComponent();
}

void AKingdomEnvironmentActor::BuildCastle(UStaticMesh* Cube, UStaticMesh* Cylinder, UStaticMesh* Cone, UStaticMesh* Sphere)
{
    // Main keep: layered stone silhouette, roof tiers and narrow slit windows.
    AddShape(Cube, TEXT("KeepFoundation"), FVector(0,0,115), FVector(5.0f,5.0f,0.65f));
    AddShape(Cube, TEXT("CastleKeep"), FVector(0,0,245), FVector(4.2f,4.2f,3.0f));
    AddShape(Cube, TEXT("KeepUpperHall"), FVector(0,0,475), FVector(3.2f,3.2f,1.6f));
    AddShape(Cube, TEXT("KeepCornice"), FVector(0,0,590), FVector(3.5f,3.5f,0.18f));
    AddShape(Cone, TEXT("KeepRoof"), FVector(0,0,710), FVector(4.0f,4.0f,2.4f));
    for (int32 Side=0; Side<4; ++Side)
    {
        const float A = Side * 90.0f;
        const FVector Dir(FMath::Cos(FMath::DegreesToRadians(A)), FMath::Sin(FMath::DegreesToRadians(A)), 0);
        const FVector SidePos = Dir * 425.0f;
        AddShape(Cube, *FString::Printf(TEXT("KeepArrowSlit_%d"),Side),
            SidePos + FVector(0,0,290), FVector(0.10f,0.10f,0.72f), FRotator(0,A,0));
        AddShape(Cube, *FString::Printf(TEXT("UpperWindow_%d"),Side),
            Dir * 325.0f + FVector(0,0,500), FVector(0.12f,0.42f,0.52f), FRotator(0,A,0));
    }

    // Four defensive towers with wider stone collars and crenellated crowns.
    const FVector TowerSpots[] = {
        FVector(-620,-520,130), FVector(620,-520,130),
        FVector(-620,520,130), FVector(620,520,130)
    };
    for (int32 i=0; i<4; ++i)
    {
        const FVector P = TowerSpots[i];
        AddShape(Cylinder, *FString::Printf(TEXT("CastleTower_%d"),i), P, FVector(1.45f,1.45f,3.2f));
        AddShape(Cylinder, *FString::Printf(TEXT("TowerStoneBand_%d"),i), P+FVector(0,0,260), FVector(1.58f,1.58f,0.22f));
        AddShape(Cone, *FString::Printf(TEXT("TowerRoof_%d"),i), P+FVector(0,0,350), FVector(1.8f,1.8f,1.65f));
        for (int32 Merlon=0; Merlon<8; ++Merlon)
        {
            const float Angle = Merlon * 45.0f;
            const FVector Offset(FMath::Cos(FMath::DegreesToRadians(Angle))*145.0f,
                FMath::Sin(FMath::DegreesToRadians(Angle))*145.0f, 300.0f);
            AddShape(Cube, *FString::Printf(TEXT("TowerMerlon_%d_%d"),i,Merlon),
                P+Offset, FVector(0.30f,0.30f,0.48f), FRotator(0,Angle,0));
        }
        AddShape(Cube, *FString::Printf(TEXT("TowerArrowWindow_%d"),i),
            P+FVector(0,-146,130), FVector(0.10f,0.12f,0.62f));
        AddTorch(Cylinder, Sphere, *FString::Printf(TEXT("TowerTorch_%d"),i), P+FVector(0,-190,310));
    }

    // Curtain walls with repeating crenellations, buttresses and gate detail.
    AddShape(Cube, TEXT("NorthWall"), FVector(0,520,95), FVector(13,0.8f,1.8f));
    AddShape(Cube, TEXT("SouthWall"), FVector(0,-520,95), FVector(13,0.8f,1.8f));
    AddShape(Cube, TEXT("EastWall"), FVector(620,0,95), FVector(0.8f,11,1.8f));
    AddShape(Cube, TEXT("WestWall"), FVector(-620,0,95), FVector(0.8f,11,1.8f));
    for (int32 i=0; i<17; ++i)
    {
        const float X = -1200.0f + i*150.0f;
        AddShape(Cube, *FString::Printf(TEXT("NorthMerlon_%d"),i), FVector(X,520,285), FVector(0.42f,0.92f,0.42f));
        AddShape(Cube, *FString::Printf(TEXT("SouthMerlon_%d"),i), FVector(X,-520,285), FVector(0.42f,0.92f,0.42f));
    }
    for (int32 i=0; i<14; ++i)
    {
        const float Y = -950.0f + i*145.0f;
        AddShape(Cube, *FString::Printf(TEXT("EastMerlon_%d"),i), FVector(620,Y,285), FVector(0.92f,0.42f,0.42f));
        AddShape(Cube, *FString::Printf(TEXT("WestMerlon_%d"),i), FVector(-620,Y,285), FVector(0.92f,0.42f,0.42f));
    }
    for (int32 i=0; i<8; ++i)
    {
        const float X = -1050.0f + i*300.0f;
        AddShape(Cube, *FString::Printf(TEXT("WallButtressN_%d"),i), FVector(X,600,85), FVector(0.42f,0.48f,2.15f));
        AddShape(Cube, *FString::Printf(TEXT("WallButtressS_%d"),i), FVector(X,-600,85), FVector(0.42f,0.48f,2.15f));
    }

    // Gatehouse, layered arch surround, portcullis bars and royal banner.
    AddShape(Cube, TEXT("Gatehouse"), FVector(0,-520,210), FVector(2.6f,1.1f,2.7f));
    AddShape(Cube, TEXT("GateArchLintel"), FVector(0,-635,370), FVector(2.0f,0.22f,0.25f));
    AddShape(Cube, TEXT("GateLeftPillar"), FVector(-180,-635,210), FVector(0.28f,0.28f,2.2f));
    AddShape(Cube, TEXT("GateRightPillar"), FVector(180,-635,210), FVector(0.28f,0.28f,2.2f));
    AddShape(Cube, TEXT("GateOpening"), FVector(0,-590,50), FVector(1.25f,0.18f,1.35f));
    for (int32 Bar=0; Bar<7; ++Bar)
        AddShape(Cylinder, *FString::Printf(TEXT("PortcullisBar_%d"),Bar),
            FVector(-105+Bar*35,-625,70), FVector(0.045f,0.045f,1.15f));
    AddShape(Cylinder, TEXT("RoyalBannerPole"), FVector(0,-650,520), FVector(0.045f,0.045f,2.0f));
    AddShape(Cube, TEXT("RoyalBanner"), FVector(0,-650,420), FVector(0.72f,0.06f,0.78f));
    AddTorch(Cylinder, Sphere, TEXT("GateTorchLeft"), FVector(-250,-650,180));
    AddTorch(Cylinder, SphereAssetPlaceholder, TEXT("GateTorchRight"), FVector(250,-650,180));

    // Road, lantern pylons and stone paving accents.
    AddShape(Cube, TEXT("CastleRoad"), FVector(0,-1550,-65), FVector(2.4f,8.5f,0.12f));
    for (int32 i=0; i<5; ++i)
    {
        const float Y = -850.0f - i*340.0f;
        for (int32 Side=-1; Side<=1; Side+=2)
        {
            const FVector P(Side*360.0f,Y,0);
            AddShape(Cylinder, *FString::Printf(TEXT("RoadLampBase_%d_%d"),i,Side), P, FVector(0.42f,0.42f,0.38f));
            AddShape(Cylinder, *FString::Printf(TEXT("RoadLampPost_%d_%d"),i,Side), P+FVector(0,0,105), FVector(0.12f,0.12f,1.8f));
            AddShape(Cylinder, *FString::Printf(TEXT("RoadLampGlow_%d_%d"),i,Side), P+FVector(0,0,220), FVector(0.28f,0.28f,0.28f));
            AddTorch(Cylinder, Sphere, *FString::Printf(TEXT("RoadTorch_%d_%d"),i,Side), P+FVector(0,0,150));
        }
    }
}

void AKingdomEnvironmentActor::BuildForest(UStaticMesh* Cylinder, UStaticMesh* Cone, UStaticMesh* Sphere)
{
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
        AddShape(Cone, *FString::Printf(TEXT("PineCanopyLower_%d"),i), P + FVector(0,0,260), FVector(1.25f,1.25f,Height));
        AddShape(Cone, *FString::Printf(TEXT("PineCanopyUpper_%d"),i), P + FVector(0,0,420), FVector(0.92f,0.92f,Height*0.82f));
        if (i % 3 == 0)
            AddShape(Sphere, *FString::Printf(TEXT("Boulder_%d"),i), P + FVector(150,80,15), FVector(1.2f,0.9f,0.7f));
    }

    // Scattered standing stones and broken-column ruins around the valley.
    const FVector Ruins[] = {
        FVector(-1500,1250,-30), FVector(1500,1350,-30), FVector(-2400,-1750,-30),
        FVector(2450,-1650,-30), FVector(0,2750,-30), FVector(0,-2750,-30)
    };
    for (int32 i=0; i<UE_ARRAY_COUNT(Ruins); ++i)
    {
        AddShape(Cylinder, *FString::Printf(TEXT("AncientPillar_%d"),i), Ruins[i], FVector(0.45f,0.45f,2.0f));
        AddShape(Cylinder, *FString::Printf(TEXT("PillarCapital_%d"),i), Ruins[i]+FVector(0,0,210), FVector(0.68f,0.68f,0.22f));
        if (i%2==0)
            AddShape(Cube, *FString::Printf(TEXT("FallenStone_%d"),i), Ruins[i]+FVector(130,0,-15), FVector(1.4f,0.35f,0.22f), FRotator(0,0,18));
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
        AddShape(Sphere, *FString::Printf(TEXT("DistantMountain_%d"),i), Peaks[i], FVector(S,S,S*0.7f));
        AddShape(Cone, *FString::Printf(TEXT("MountainPeak_%d"),i), Peaks[i] + FVector(0,0,520), FVector(S*0.55f,S*0.55f,S*0.75f));
    }
}
