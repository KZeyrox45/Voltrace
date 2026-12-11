#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VoltraceSaveSubsystem.generated.h"

class APlayerController;
class UVoltraceSaveGame;

UCLASS()
class VOLTRACE_API UVoltraceSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	// Save the current state (player position, switches, doors) to disk
	bool SaveCheckpoint(APlayerController* PlayerController);

	bool HasSave() const;

	// Read the saved file; return null if it does not exist. Use it immediately; do not keep it for long
	UVoltraceSaveGame* LoadSave() const;

	void DeleteSave();
};
