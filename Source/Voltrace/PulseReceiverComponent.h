// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PulseReceiverComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPulseReceivedSignature, AActor*, Shooter);

UCLASS( ClassGroup=(Voltrace), meta=(BlueprintSpawnableComponent) )
class VOLTRACE_API UPulseReceiverComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPulseReceiverComponent();

	// Called by gunfire when the pulse beam hits this actor
	void ReceivePulse(AActor* Shooter);

	UPROPERTY(BlueprintAssignable, Category = "Pulse")
	FOnPulseReceivedSignature OnPulseReceived;
};
