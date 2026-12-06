// Fill out your copyright notice in the Description page of Project Settings.


#include "PulseGunComponent.h"

#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "PulseReceiverComponent.h"

// Sets default values for this component's properties
UPulseGunComponent::UPulseGunComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
}


// Called when the game starts
void UPulseGunComponent::Fire()
{
	UWorld* World = GetWorld();
	const APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!World || !OwnerPawn || !OwnerPawn->GetController())
	{
		return;
	}

	const float Now = World->GetTimeSeconds();
	if (Now - LastFireTime < CooldownSeconds)
	{
		return;
	}
	LastFireTime = Now;

	FVector ViewLocation;
	FRotator ViewRotation;
	OwnerPawn->GetController()->GetPlayerViewPoint(ViewLocation, ViewRotation);

	const FVector End = ViewLocation + ViewRotation.Vector() * Range;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetOwner());

	FHitResult Hit;
	const bool bHit = World->LineTraceSingleByChannel(Hit, ViewLocation, End, ECC_Visibility, Params);

#if ENABLE_DRAW_DEBUG
	// Vẽ tia từ vị trí "nòng súng" ước lượng để nhìn thấy trong góc nhìn thứ nhất.
	const FVector Muzzle = ViewLocation + ViewRotation.RotateVector(FVector(30.f, 15.f, -15.f));
	DrawDebugLine(World, Muzzle, bHit ? Hit.ImpactPoint : End, FColor::Cyan, false, 0.3f, 0, 1.5f);
	if (bHit)
	{
		DrawDebugSphere(World, Hit.ImpactPoint, 8.f, 8, FColor::Cyan, false, 1.f);
	}
#endif

	if (!bHit)
	{
		return;
	}

	AActor* HitActor = Hit.GetActor();
	if (!HitActor)
	{
		return;
	}

	if (UPulseReceiverComponent* Receiver = HitActor->FindComponentByClass<UPulseReceiverComponent>())
	{
		Receiver->ReceivePulse(GetOwner());
	}
}
