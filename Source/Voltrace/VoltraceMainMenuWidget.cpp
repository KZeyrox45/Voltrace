#include "VoltraceMainMenuWidget.h"

#include "Components/Button.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UVoltraceMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (PlayButton)
	{
		PlayButton->OnClicked.AddUniqueDynamic(this, &UVoltraceMainMenuWidget::OnPlayClicked);
	}
	if (QuitButton)
	{
		QuitButton->OnClicked.AddUniqueDynamic(this, &UVoltraceMainMenuWidget::OnQuitClicked);
	}
}

void UVoltraceMainMenuWidget::OnPlayClicked()
{
	if (GameLevel.IsNull())
	{
		return;
	}

	// Reset the viewport to play mode BEFORE switching levels:
	// this setting resides within the viewport, so it persists after a new level is loaded
	if (APlayerController* PlayerController = GetOwningPlayer())
	{
		PlayerController->SetInputMode(FInputModeGameOnly());
		PlayerController->bShowMouseCursor = false;
	}

	UGameplayStatics::OpenLevelBySoftObjectPtr(this, GameLevel);
}

void UVoltraceMainMenuWidget::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}