#include "VoltraceDoor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "VoltraceSwitch.h"

// Sets default values
AVoltraceDoor::AVoltraceDoor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	DoorRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DoorRoot"));
	SetRootComponent(DoorRoot);

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(DoorRoot);
}

// Called when the game starts or when spawned
void AVoltraceDoor::BeginPlay()
{
	Super::BeginPlay();
	
	ClosedLocation = DoorMesh->GetRelativeLocation();
	OpenLocation = ClosedLocation + OpenOffset;

	for (AVoltraceSwitch* Switch : RequiredSwitches)
	{
		if (Switch)
		{
			Switch->OnSwitchChanged.AddDynamic(this, &AVoltraceDoor::HandleSwitchChanged);
		}
	}
}

// Called every frame
void AVoltraceDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const FVector Target = bOpen ? OpenLocation : ClosedLocation;
	const FVector NewLocation = FMath::VInterpConstantTo(DoorMesh->GetRelativeLocation(), Target, DeltaTime, OpenSpeed);
	DoorMesh->SetRelativeLocation(NewLocation);

	if (NewLocation.Equals(Target, 0.1f))
	{
		SetActorTickEnabled(false);
	}
}

void AVoltraceDoor::HandleSwitchChanged(AVoltraceSwitch* Switch, bool bActive)
{
	EvaluateSwitches();
}

void AVoltraceDoor::EvaluateSwitches()
{
	bool bAllActive = !RequiredSwitches.IsEmpty();
	for (const AVoltraceSwitch* Switch : RequiredSwitches)
	{
		if (!Switch || !Switch->IsActive())
		{
			bAllActive = false;
			break;
		}
	}

	if (bAllActive)
	{
		SetOpen(true);
	}
	else if (!bStayOpen)
	{
		SetOpen(false);
	}
}

void AVoltraceDoor::SetOpen(bool bNewOpen)
{
	if (bOpen == bNewOpen)
	{
		return;
	}

	bOpen = bNewOpen;
	SetActorTickEnabled(true);
}

void AVoltraceDoor::SnapOpen()
{
	bOpen = true;
	DoorMesh->SetRelativeLocation(OpenLocation);
	SetActorTickEnabled(false);
}
