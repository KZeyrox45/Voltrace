#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "VoltraceSaveGame.generated.h"

UCLASS()
class VOLTRACE_API UVoltraceSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	// A format version, included so that older files can still be read even after the structure has changed
	UPROPERTY()
	int32 Version = 1;

	UPROPERTY()
	FString LevelName;

	UPROPERTY()
	FTransform PlayerTransform;

	UPROPERTY()
	FRotator ControlRotation = FRotator::ZeroRotator;

	// Internal names of the switches that are currently on
	UPROPERTY()
	TArray<FName> ActiveSwitches;

	// Internal names of the doors that are currently open
	UPROPERTY()
	TArray<FName> OpenDoors;

	UPROPERTY()
	FDateTime SavedAt;
};
