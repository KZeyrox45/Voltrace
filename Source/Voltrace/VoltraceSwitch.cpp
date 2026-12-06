// Fill out your copyright notice in the Description page of Project Settings.


#include "VoltraceSwitch.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "InteractableComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "PulseReceiverComponent.h"
#include "TimerManager.h"

namespace
{
	// Parameter names in the M_Switch material
	const FName StateColorParameter(TEXT("StateColor"));
}

// Sets default values
AVoltraceSwitch::AVoltraceSwitch()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	Interactable = CreateDefaultSubobject<UInteractableComponent>(TEXT("Interactable"));
	PulseReceiver = CreateDefaultSubobject<UPulseReceiverComponent>(TEXT("PulseReceiver"));
}

// Called when the game starts or when spawned
void AVoltraceSwitch::BeginPlay()
{
	Super::BeginPlay();
	
	StateMaterial = Mesh->CreateAndSetMaterialInstanceDynamic(0);

	// Only subscribe to listen using the activation method selected for this installation
	if (Trigger == ESwitchTrigger::Interact)
	{
		Interactable->OnInteract.AddDynamic(this, &AVoltraceSwitch::HandleInteract);
	}
	else
	{
		PulseReceiver->OnPulseReceived.AddDynamic(this, &AVoltraceSwitch::HandlePulse);
	}

	UpdateVisual();
}

void AVoltraceSwitch::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(ResetTimerHandle);
	Super::EndPlay(EndPlayReason);
}

void AVoltraceSwitch::HandleInteract(AActor* Interactor)
{
	Activate();
}

void AVoltraceSwitch::HandlePulse(AActor* Shooter)
{
	Activate();
}

void AVoltraceSwitch::Activate()
{
	SetActive(true);

	// Gọi SetTimer lại với cùng một handle sẽ đặt lại đồng hồ đếm.
	if (ResetTimeSeconds > 0.f)
	{
		GetWorldTimerManager().SetTimer(ResetTimerHandle, this, &AVoltraceSwitch::Deactivate, ResetTimeSeconds, false);
	}
}

void AVoltraceSwitch::Deactivate()
{
	SetActive(false);
}

void AVoltraceSwitch::SetActive(bool bNewActive)
{
	if (bActive == bNewActive)
	{
		return;
	}

	bActive = bNewActive;
	UpdateVisual();
	OnSwitchChanged.Broadcast(this, bActive);
}

void AVoltraceSwitch::UpdateVisual()
{
	if (StateMaterial)
	{
		StateMaterial->SetVectorParameterValue(StateColorParameter, bActive ? FLinearColor::Green : FLinearColor::Red);
	}
}

