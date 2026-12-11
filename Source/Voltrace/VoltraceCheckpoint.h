#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoltraceCheckpoint.generated.h"

class UBoxComponent;

UCLASS()
class VOLTRACE_API AVoltraceCheckpoint : public AActor
{
	GENERATED_BODY()
	
public:
	AVoltraceCheckpoint();

protected:
	virtual void BeginPlay() override;

	// The required signature for the OnComponentBeginOverlap event
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> Trigger;

private:
	bool bUsed = false;
};
