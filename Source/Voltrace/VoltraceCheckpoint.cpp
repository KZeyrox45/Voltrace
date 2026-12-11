#include "VoltraceCheckpoint.h"

#include "Components/BoxComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "VoltraceSaveSubsystem.h"

// Sets default values
AVoltraceCheckpoint::AVoltraceCheckpoint()
{
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetBoxExtent(FVector(50.f, 150.f, 100.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	Trigger->SetGenerateOverlapEvents(true);
	Trigger->SetHiddenInGame(true);
}

void AVoltraceCheckpoint::BeginPlay()
{
	Super::BeginPlay();
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AVoltraceCheckpoint::OnOverlapBegin);
}

void AVoltraceCheckpoint::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bUsed)
	{
		return;
	}

	const APawn* Pawn = Cast<APawn>(OtherActor);
	APlayerController* PlayerController = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	if (!PlayerController)
	{
		return;
	}

	UGameInstance* GameInstance = GetGameInstance();
	UVoltraceSaveSubsystem* SaveSubsystem = GameInstance ? GameInstance->GetSubsystem<UVoltraceSaveSubsystem>() : nullptr;
	if (SaveSubsystem && SaveSubsystem->SaveCheckpoint(PlayerController))
	{
		bUsed = true;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, TEXT("Checkpoint saved"));
		}
	}
}
