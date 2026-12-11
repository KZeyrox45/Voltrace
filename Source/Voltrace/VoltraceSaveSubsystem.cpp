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
		if (It->IsActive())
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

	UE_LOG(LogTemp, Display, TEXT("[Save] Saved=%d Level=%s Switches=%d Doors=%d Location=%s"),
		bSaved ? 1 : 0, *SaveData->LevelName, SaveData->ActiveSwitches.Num(), SaveData->OpenDoors.Num(),
		*SaveData->PlayerTransform.GetLocation().ToString());
	for (const FName& Name : SaveData->ActiveSwitches)
	{
		UE_LOG(LogTemp, Display, TEXT("[Save]   active switch: %s"), *Name.ToString());
	}
	for (const FName& Name : SaveData->OpenDoors)
	{
		UE_LOG(LogTemp, Display, TEXT("[Save]   open door: %s"), *Name.ToString());
	}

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