#include "VoltraceSaveSubsystem.h"

#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "VoltraceDoor.h"
#include "VoltraceSaveGame.h"
#include "VoltraceSwitch.h"

namespace
{
	const FString SaveSlotName(TEXT("VoltraceSave"));
	constexpr int32 SaveUserIndex = 0;
}

bool UVoltraceSaveSubsystem::SaveCheckpoint(APlayerController* PlayerController)
{
	UWorld* World = GetWorld();
	const APawn* Pawn = PlayerController ? PlayerController->GetPawn() : nullptr;
	if (!World || !Pawn)
	{
		return false;
	}

	UVoltraceSaveGame* SaveData = Cast<UVoltraceSaveGame>(
		UGameplayStatics::CreateSaveGameObject(UVoltraceSaveGame::StaticClass()));
	if (!SaveData)
	{
		return false;
	}

	SaveData->LevelName = UGameplayStatics::GetCurrentLevelName(World, true);
	SaveData->PlayerTransform = Pawn->GetActorTransform();
	SaveData->ControlRotation = PlayerController->GetControlRotation();
	SaveData->SavedAt = FDateTime::Now();

	for (TActorIterator<AVoltraceSwitch> It(World); It; ++It)
	{
		// Only permanent switch settings are saved; timer-based switch states are temporary
		if (It->IsActive() && It->IsLatching())
		{
			SaveData->ActiveSwitches.Add(It->GetFName());
		}
	}

	for (TActorIterator<AVoltraceDoor> It(World); It; ++It)
	{
		if (It->IsOpen())
		{
			SaveData->OpenDoors.Add(It->GetFName());
		}
	}

	const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveData, SaveSlotName, SaveUserIndex);
	if (bSaved)
	{
		bRunHasCheckpoint = true;
	}

	UE_LOG(LogTemp, Display, TEXT("[Save] Saved=%d Level=%s Switches=%d Doors=%d Location=%s"),
		bSaved ? 1 : 0, *SaveData->LevelName, SaveData->ActiveSwitches.Num(), SaveData->OpenDoors.Num(),
		*SaveData->PlayerTransform.GetLocation().ToString());

	return bSaved;
}

bool UVoltraceSaveSubsystem::HasSave() const
{
	return UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex);
}

UVoltraceSaveGame* UVoltraceSaveSubsystem::LoadSave() const
{
	if (!HasSave())
	{
		return nullptr;
	}
	return Cast<UVoltraceSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex));
}

void UVoltraceSaveSubsystem::DeleteSave()
{
	UGameplayStatics::DeleteGameInSlot(SaveSlotName, SaveUserIndex);
}

void UVoltraceSaveSubsystem::ApplyPendingLoad(APlayerController* PlayerController)
{
	if (!bPendingLoad)
	{
		return;
	}
	bPendingLoad = false;

	UWorld* World = GetWorld();
	APawn* Pawn = PlayerController ? PlayerController->GetPawn() : nullptr;
	const UVoltraceSaveGame* SaveData = LoadSave();
	if (!World || !Pawn || !SaveData)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Save] Cannot apply save: World=%d Pawn=%d Data=%d"),
			World ? 1 : 0, Pawn ? 1 : 0, SaveData ? 1 : 0);
		return;
	}

	Pawn->SetActorLocationAndRotation(SaveData->PlayerTransform.GetLocation(), SaveData->PlayerTransform.GetRotation(),
		false, nullptr, ETeleportType::TeleportPhysics);
	PlayerController->SetControlRotation(SaveData->ControlRotation);

	int32 SwitchesRestored = 0;
	for (TActorIterator<AVoltraceSwitch> It(World); It; ++It)
	{
		if (SaveData->ActiveSwitches.Contains(It->GetFName()))
		{
			It->RestoreActive();
			++SwitchesRestored;
		}
	}

	int32 DoorsRestored = 0;
	for (TActorIterator<AVoltraceDoor> It(World); It; ++It)
	{
		if (SaveData->OpenDoors.Contains(It->GetFName()))
		{
			It->SnapOpen();
			++DoorsRestored;
		}
	}

	UE_LOG(LogTemp, Display, TEXT("[Save] Applied: Switches=%d/%d Doors=%d/%d Location=%s"),
		SwitchesRestored, SaveData->ActiveSwitches.Num(), DoorsRestored, SaveData->OpenDoors.Num(),
		*SaveData->PlayerTransform.GetLocation().ToString());
}