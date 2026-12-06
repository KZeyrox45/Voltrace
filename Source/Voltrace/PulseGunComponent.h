// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PulseGunComponent.generated.h"


UCLASS( ClassGroup=(Voltrace), meta=(BlueprintSpawnableComponent) )
class VOLTRACE_API UPulseGunComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPulseGunComponent();

	// Fire a pulse in the direction the player is looking
	void Fire();

protected:
	// Range, in cm (5000 = 50 meters)
	UPROPERTY(EditDefaultsOnly, Category = "Pulse", meta = (ClampMin = "100.0"))
	float Range = 5000.f;

	// The waiting time between two shots, in seconds
	UPROPERTY(EditDefaultsOnly, Category = "Pulse", meta = (ClampMin = "0.0"))
	float CooldownSeconds = 0.4f;

private:
	float LastFireTime = -1000.f;
};
