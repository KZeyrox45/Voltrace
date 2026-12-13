#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoltraceTurret.generated.h"

class UMaterialInstanceDynamic;
class UPulseReceiverComponent;
class UStaticMeshComponent;

UENUM()
enum class ETurretState : uint8
{
	Idle,
	Aiming,
	Stunned
};

UCLASS()
class VOLTRACE_API AVoltraceTurret : public AActor
{
	GENERATED_BODY()
	
public:
	AVoltraceTurret();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void HandlePulse(AActor* Shooter);

	// Runs in a cycle: finds a target and decides whether to change state
	void Sense();

	// Is the target within range, within the field of view, and unobstructed?
	bool CanSee(const AActor* Candidate) const;

	void Fire();
	void SetState(ETurretState NewState);
	void EndStun();
	void UpdateVisual();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> TurretRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	// Section for rotation toward the target
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> HeadPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> HeadMesh;

	// Muzzle point (used for drawing the firing ray)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Muzzle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPulseReceiverComponent> PulseReceiver;

	// Maximum visibility, cm
	UPROPERTY(EditAnywhere, Category = "Turret", meta = (ClampMin = "100.0"))
	float DetectionRange = 1500.f;

	// Total aperture angle of the visual cone, in degrees (90 means ±45 degrees relative to the forward direction of the tower)
	UPROPERTY(EditAnywhere, Category = "Turret", meta = (ClampMin = "10.0", ClampMax = "360.0"))
	float FieldOfViewDegrees = 90.f;

	// Time spent aiming before the first shot, in seconds
	UPROPERTY(EditAnywhere, Category = "Turret", meta = (ClampMin = "0.0"))
	float AimTime = 1.f;

	// Interval between two shots, in seconds
	UPROPERTY(EditAnywhere, Category = "Turret", meta = (ClampMin = "0.1"))
	float FireInterval = 1.5f;

	UPROPERTY(EditAnywhere, Category = "Turret", meta = (ClampMin = "0.0"))
	float Damage = 15.f;

	// Duration of paralysis after being struck by an electrical pulse, in seconds
	UPROPERTY(EditAnywhere, Category = "Turret", meta = (ClampMin = "0.1"))
	float StunDuration = 5.f;

	// Turn rate, in degrees per second
	UPROPERTY(EditAnywhere, Category = "Turret", meta = (ClampMin = "1.0"))
	float TurnSpeed = 120.f;

	// Vision check cycle, in seconds
	UPROPERTY(EditAnywhere, Category = "Turret", meta = (ClampMin = "0.02"))
	float SenseInterval = 0.1f;

private:
	ETurretState State = ETurretState::Idle;
	TWeakObjectPtr<AActor> Target;
	float AimElapsed = 0.f;
	float NextFireTime = 0.f;

	FTimerHandle SenseTimerHandle;
	FTimerHandle StunTimerHandle;
	FTimerHandle FlashTimerHandle;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> HeadMaterial;
};
