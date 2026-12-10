#include "VoltracePauseMenuWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "VoltracePlayerController.h"

void UVoltracePauseMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// AddUnique: NativeConstruct can rerun each time a widget is added to the screen
	if (ResumeButton)
	{
		ResumeButton->OnClicked.AddUniqueDynamic(this, &UVoltracePauseMenuWidget::OnResumeClicked);
	}
	if (RestartButton)
	{
		RestartButton->OnClicked.AddUniqueDynamic(this, &UVoltracePauseMenuWidget::OnRestartClicked);
	}
	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.AddUniqueDynamic(this, &UVoltracePauseMenuWidget::OnMainMenuClicked);
	}
	if (QuitButton)
	{
		QuitButton->OnClicked.AddUniqueDynamic(this, &UVoltracePauseMenuWidget::OnQuitClicked);
	}
}

void UVoltracePauseMenuWidget::OnResumeClicked()
{
	if (AVoltracePlayerController* PlayerController = Cast<AVoltracePlayerController>(GetOwningPlayer()))
	{
		PlayerController->SetPauseMenuOpen(false);
	}
}

void UVoltracePauseMenuWidget::OnRestartClicked()
{
	AVoltracePlayerController* PlayerController = Cast<AVoltracePlayerController>(GetOwningPlayer());
	if (!PlayerController)
	{
		return;
	}

	// Close the menu first: unpause and return input mode to GameOnly
	PlayerController->SetPauseMenuOpen(false);
	UGameplayStatics::OpenLevel(PlayerController, FName(*UGameplayStatics::GetCurrentLevelName(PlayerController, true)));
}

void UVoltracePauseMenuWidget::OnMainMenuClicked()
{
	AVoltracePlayerController* PlayerController = Cast<AVoltracePlayerController>(GetOwningPlayer());
	if (!PlayerController || MainMenuLevel.IsNull())
	{
		return;
	}

	PlayerController->SetPauseMenuOpen(false);
	UGameplayStatics::OpenLevelBySoftObjectPtr(PlayerController, MainMenuLevel);
}

void UVoltracePauseMenuWidget::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}