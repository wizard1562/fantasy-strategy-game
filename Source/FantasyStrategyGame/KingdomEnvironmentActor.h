#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KingdomEnvironmentActor.generated.h"

class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;
class UDirectionalLightComponent;
class USkyLightComponent;
class UExponentialHeightFogComponent;

UCLASS()
class FANTASYSTRATEGYGAME_API AKingdomEnvironmentActor : public AActor
{
    GENERATED_BODY()

public:
    AKingdomEnvironmentActor();

private:
    UStaticMeshComponent* AddShape(UStaticMesh* Mesh, const TCHAR* Name,
        const FVector& Location, const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator);

    void AddTorch(UStaticMesh* Cylinder, UStaticMesh* Sphere, const TCHAR* Name, const FVector& Location);
    void BuildCastle(UStaticMesh* Cube, UStaticMesh* Cylinder, UStaticMesh* Cone, UStaticMesh* Sphere);
    void BuildForest(UStaticMesh* Cylinder, UStaticMesh* Cone, UStaticMesh* Sphere);
    void BuildMountains(UStaticMesh* Sphere, UStaticMesh* Cone);

    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="Lighting")
    TObjectPtr<UDirectionalLightComponent> SunLight;

    UPROPERTY(VisibleAnywhere, Category="Lighting")
    TObjectPtr<USkyLightComponent> AmbientLight;

    UPROPERTY(VisibleAnywhere, Category="Lighting")
    TObjectPtr<UExponentialHeightFogComponent> AtmosphereFog;
};
