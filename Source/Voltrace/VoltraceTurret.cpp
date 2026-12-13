#include "VoltraceTurret.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/Pawn.h"
#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "PulseReceiverComponent.h"
#include "TimerManager.h"

namespace
{
	// Color parameter in a material (used in conjunction with M_Switch)
	const FName StateColorParameter(TEXT("StateColor"));
}

AVoltraceTurret::AVoltraceTurret()
{
	PrimaryActorTick.bCanEverTick = true;

	TurretRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TurretRoot"));
	SetRootComponent(TurretRoot);

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetupAttachment(TurretRoot);

	HeadPivot = CreateDefaultSubobject<USceneComponent>(TEXT("HeadPivot"));
	HeadPivot->SetupAttachment(TurretRoot);
	HeadPivot->SetRelativeLocation(FVector(0.f, 0.f, 70.f));

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadMesh"));
	HeadMesh->SetupAttachment(HeadPivot);

	Muzzle = CreateDefaultSubobject<USceneComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(HeadPivot);
	Muzzle->SetRelativeLocation(FVector(75.f, 0.f, 0.f));

	PulseReceiver = CreateDefaultSubobject<UPulseReceiverComponent>(TEXT("PulseReceiver"));
}

void AVoltraceTurret::BeginPlay()
{
	Super::BeginPlay();
	
	HeadMaterial = HeadMesh->CreateAndSetMaterialInstanceDynamic(0);
	PulseReceiver->OnPulseReceived.AddDynamic(this, &AVoltraceTurret::HandlePulse);

	GetWorldTimerManager().SetTimer(SenseTimerHandle, this, &AVoltraceTurret::Sense, SenseInterval, true);
	UpdateVisual();
}

void AVoltraceTurret::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(SenseTimerHandle);
	GetWorldTimerManager().ClearTimer(StunTimerHandle);
	GetWorldTimerManager().ClearTimer(FlashTimerHandle);
	Super::EndPlay(EndPlayReason);
}

void AVoltraceTurret::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Defaults to returning to the resting orientation (the tower's forward-facing direction). Remains stationary when paralyzed
	FRotator DesiredRotation = GetActorRotation();
	if (State == ETurretState::Stunned)
	{
		DesiredRotation = HeadPivot->GetComponentRotation();
	}
	else if (State == ETurretState::Aiming && Target.IsValid())
	{
		DesiredRotation = (Target->GetActorLocation() - HeadPivot->GetComponentLocation()).Rotation();

		AimElapsed += DeltaTime;
		if (AimElapsed >= AimTime && GetWorld()->GetTimeSeconds() >= NextFireTime)
		{
			Fire();
		}
	}

	HeadPivot->SetWorldRotation(
		FMath::RInterpConstantTo(HeadPivot->GetComponentRotation(), DesiredRotation, DeltaTime, TurnSpeed));
}

void AVoltraceTurret::Sense()
{
	if (State == ETurretState::Stunned)
	{
		return;
	}

	APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
	const UHealthComponent* PlayerHealth = Player ? Player->FindComponentByClass<UHealthComponent>() : nullptr;
	const bool bTargetValid = Player && !(PlayerHealth && PlayerHealth->IsDead());

	if (bTargetValid && CanSee(Player))
	{
		Target = Player;
		if (State == ETurretState::Idle)
		{
			SetState(ETurretState::Aiming);
		}
	}
	else
	{
		Target = nullptr;
		if (State == ETurretState::Aiming)
		{
			SetState(ETurretState::Idle);
		}
	}
}

bool AVoltraceTurret::CanSee(const AActor* Candidate) const
{
	const FVector Origin = HeadPivot->GetComponentLocation();
	const FVector TargetLocation = Candidate->GetActorLocation();
	const FVector ToTarget = TargetLocation - Origin;

	// 1) Within range (comparing squares to avoid square roots)
	if (ToTarget.SizeSquared() > FMath::Square(DetectionRange))
	{
		return false;
	}

	// 2) In a cone: compare the dot product with the cosine of the half-opening angle
	const float CosHalfFov = FMath::Cos(FMath::DegreesToRadians(FieldOfViewDegrees * 0.5f));
	if (FVector::DotProduct(GetActorForwardVector(), ToTarget.GetSafeNormal()) < CosHalfFov)
	{
		return false;
	}

	// 3) Not obstructed. The beam stops exactly at the target, so it does not depend on whether the target blocks this channel or not
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Origin, TargetLocation, ECC_Visibility, Params);
	return !bHit || Hit.GetActor() == Candidate;
}

void AVoltraceTurret::Fire()
{
	AActor* Victim = Target.Get();
	if (!Victim)
	{
		return;
	}

	NextFireTime = GetWorld()->GetTimeSeconds() + FireInterval;

	// Re-check at the moment of firing: the player might have taken cover or moved outside the cone
	if (!CanSee(Victim))
	{
		return;
	}

#if ENABLE_DRAW_DEBUG
	DrawDebugLine(GetWorld(), Muzzle->GetComponentLocation(), Victim->GetActorLocation(), FColor::Red, false, 0.2f, 0, 3.f);
#endif

	UGameplayStatics::ApplyDamage(Victim, Damage, nullptr, this, UDamageType::StaticClass());

	// Flashes red briefly, then returns to its status color
	if (HeadMaterial)
	{
		HeadMaterial->SetVectorParameterValue(StateColorParameter, FLinearColor::Red);
	}
	GetWorldTimerManager().SetTimer(FlashTimerHandle, this, &AVoltraceTurret::UpdateVisual, 0.2f, false);
}

void AVoltraceTurret::HandlePulse(AActor* Shooter)
{
	Target = nullptr;
	SetState(ETurretState::Stunned);

	// Calling SetTimer again with the same handle resets the timer: each additional pulse extends the duration of the lockout period
	GetWorldTimerManager().SetTimer(StunTimerHandle, this, &AVoltraceTurret::EndStun, StunDuration, false);
}

void AVoltraceTurret::EndStun()
{
	SetState(ETurretState::Idle);
}

void AVoltraceTurret::SetState(ETurretState NewState)
{
	if (State == NewState)
	{
		return;
	}

	State = NewState;
	AimElapsed = 0.f;
	UpdateVisual();

	UE_LOG(LogTemp, Display, TEXT("[Turret] %s -> %s"), *GetName(), *UEnum::GetValueAsString(State));
}

void AVoltraceTurret::UpdateVisual()
{
	if (!HeadMaterial)
	{
		return;
	}

	FLinearColor Color = FLinearColor(0.1f, 0.8f, 0.1f); // Idle: green
	if (State == ETurretState::Aiming)
	{
		Color = FLinearColor(1.f, 0.8f, 0.f); // Aiming: yellow
	}
	else if (State == ETurretState::Stunned)
	{
		Color = FLinearColor(0.1f, 0.3f, 1.f); // Stunned: blue
	}

	HeadMaterial->SetVectorParameterValue(StateColorParameter, Color);
}
