#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TroopUnitActor.generated.h"

class UCapsuleComponent;
class UStaticMeshComponent;
class UStaticMesh;

UENUM(BlueprintType)
enum class EKingdomTeam : uint8
{
    Blue,
    Red
};

UCLASS()
class FANTASYSTRATEGYGAME_API ATroopUnitActor : public AActor
{
    GENERATED_BODY()

public:
    ATroopUnitActor();
    virtual void Tick(float DeltaSeconds) override;
    virtual void BeginPlay() override;

    void SetTeam(EKingdomTeam NewTeam);
    void SetMoveDestination(const FVector& Destination);
    void SetSelected(bool bSelected);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Unit")
    EKingdomTeam Team = EKingdomTeam::Blue;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Unit|Combat")
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Unit|Combat")
    float Health = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Unit|Combat")
    float AttackDamage = 12.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Unit|Combat")
    float AttackRange = 260.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Unit|Movement")
    float MoveSpeed = 360.0f;

    UFUNCTION(BlueprintCallable, Category="Unit")
    bool IsAlive() const { return Health > 0.0f; }

private:
    void AcquireTarget();
    void ApplyDamage(float Amount);
    void UpdateTeamAppearance();

    UPROPERTY(VisibleAnywhere, Category="Unit")
    TObjectPtr<UCapsuleComponent> CollisionRoot;

    UPROPERTY(VisibleAnywhere, Category="Unit")
    TObjectPtr<UStaticMeshComponent> Body;

    UPROPERTY(VisibleAnywhere, Category="Unit")
    TObjectPtr<UStaticMeshComponent> Head;

    UPROPERTY(VisibleAnywhere, Category="Unit")
    TObjectPtr<UStaticMeshComponent> Weapon;

    UPROPERTY(VisibleAnywhere, Category="Unit|Appearance")
    TObjectPtr<UStaticMeshComponent> Shield;

    UPROPERTY(VisibleAnywhere, Category="Unit|Appearance")
    TObjectPtr<UStaticMeshComponent> LeftShoulder;

    UPROPERTY(VisibleAnywhere, Category="Unit|Appearance")
    TObjectPtr<UStaticMeshComponent> RightShoulder;

    UPROPERTY(VisibleAnywhere, Category="Unit|Appearance")
    TObjectPtr<UStaticMeshComponent> HelmetCrest;

    UPROPERTY(VisibleAnywhere, Category="Unit|Selection")
    TObjectPtr<UStaticMeshComponent> SelectionRing;

    UPROPERTY(VisibleAnywhere, Category="Unit|Health")
    TObjectPtr<UStaticMeshComponent> HealthBarBack;

    UPROPERTY(VisibleAnywhere, Category="Unit|Health")
    TObjectPtr<UStaticMeshComponent> HealthBarFill;

    UPROPERTY()
    TObjectPtr<ATroopUnitActor> CurrentTarget;

    FVector MoveGoal = FVector::ZeroVector;
    bool bHasMoveGoal = false;
    float TargetScanTimer = 0.0f;
    float AttackTimer = 0.0f;
};
