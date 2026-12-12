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

	// Marks that the next level must be restored from a save file
	void RequestLoadOnNextLevel() { bPendingLoad = true; bRunHasCheckpoint = true; }

	// Start a new game: clear the load request and discard the checkpoint from the previous game
	void StartNewRun() { bPendingLoad = false; bRunHasCheckpoint = false; }

	// Check if the current round passed any checkpoints
	bool HasRunCheckpoint() const { return bRunHasCheckpoint; }

	// If a load is requested, restores the state from a save file and then clears the request. Called after the level's BeginPlay
	void ApplyPendingLoad(APlayerController* PlayerController);

private:
	// Since the subsystem persists throughout the session, this flag remains across level transitions
	bool bPendingLoad = false;

	bool bRunHasCheckpoint = false;
};
