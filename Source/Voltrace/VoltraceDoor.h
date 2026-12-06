// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoltraceDoor.generated.h"

class AVoltraceSwitch;
class UStaticMeshComponent;

UCLASS()
class VOLTRACE_API AVoltraceDoor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVoltraceDoor();
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void HandleSwitchChanged(AVoltraceSwitch* Switch, bool bActive);

	void EvaluateSwitches();
	void SetOpen(bool bNewOpen);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> DoorRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> DoorMesh;

	// The door will only open when ALL switches in this list are turned on
	UPROPERTY(EditInstanceOnly, Category = "Door")
	TArray<TObjectPtr<AVoltraceSwitch>> RequiredSwitches;

	// The degree of door movement when open, measured from the closed position (cm)
	UPROPERTY(EditAnywhere, Category = "Door")
	FVector OpenOffset = FVector(0.f, 0.f, 300.f);

	// Door sliding speed, cm per second
	UPROPERTY(EditAnywhere, Category = "Door", meta = (ClampMin = "1.0"))
	float OpenSpeed = 200.f;

	// If the switch is on and the door is already open, keep it open even if the switch is turned off
	UPROPERTY(EditAnywhere, Category = "Door")
	bool bStayOpen = true;

private:
	FVector ClosedLocation = FVector::ZeroVector;
	FVector OpenLocation = FVector::ZeroVector;
	bool bOpen = false;
};
