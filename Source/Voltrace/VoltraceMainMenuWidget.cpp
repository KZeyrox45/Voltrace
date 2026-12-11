#include "VoltraceMainMenuWidget.h"

#include "Components/Button.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "VoltraceSaveGame.h"
#include "VoltraceSaveSubsystem.h"

namespace
{
	UVoltraceSaveSubsystem* GetSaveSubsystem(const UObject* WorldContext)
	{
		UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(WorldContext);
		return GameInstance ? GameInstance->GetSubsystem<UVoltraceSaveSubsystem>() : nullptr;
	}

	// Set the viewport back to play mode BEFORE transitioning screens
	void ReturnToGameInput(APlayerController* PlayerController)
	{
		if (PlayerController)
		{
			PlayerController->SetInputMode(FInputModeGameOnly());
			PlayerController->bShowMouseCursor = false;
		}
	}
}

void UVoltraceMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ContinueButton)
	{
		const UVoltraceSaveSubsystem* SaveSubsystem = GetSaveSubsystem(this);
		const bool bHasSave = SaveSubsystem && SaveSubsystem->HasSave();
		ContinueButton->SetVisibility(bHasSave ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
		ContinueButton->OnClicked.AddUniqueDynamic(this, &UVoltraceMainMenuWidget::OnContinueClicked);
	}
	if (PlayButton)
	{
		PlayButton->OnClicked.AddUniqueDynamic(this, &UVoltraceMainMenuWidget::OnPlayClicked);
	}
	if (QuitButton)
	{
		QuitButton->OnClicked.AddUniqueDynamic(this, &UVoltraceMainMenuWidget::OnQuitClicked);
	}
}

void UVoltraceMainMenuWidget::OnContinueClicked()
{
	UVoltraceSaveSubsystem* SaveSubsystem = GetSaveSubsystem(this);
	const UVoltraceSaveGame* SaveData = SaveSubsystem ? SaveSubsystem->LoadSave() : nullptr;
	if (!SaveData)
	{
		return;
	}

	const FName LevelName(*SaveData->LevelName); // Retrieve immediately; do not hold onto the SaveData pointer for long
	SaveSubsystem->RequestLoadOnNextLevel();

	ReturnToGameInput(GetOwningPlayer());
	UGameplayStatics::OpenLevel(this, LevelName);
}

void UVoltraceMainMenuWidget::OnPlayClicked()
{
	if (GameLevel.IsNull())
	{
		return;
	}

	// New Game: Nothing is restored. Existing save files remain until they are overwritten by a new checkpoint
	if (UVoltraceSaveSubsystem* SaveSubsystem = GetSaveSubsystem(this))
	{
		SaveSubsystem->ClearPendingLoad();
	}

	ReturnToGameInput(GetOwningPlayer());
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, GameLevel);
}

void UVoltraceMainMenuWidget::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}