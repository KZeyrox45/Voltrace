#include "VoltraceMenuPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "VoltraceMainMenuWidget.h"

void AVoltraceMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController() || !MainMenuWidgetClass)
	{
		return;
	}

	MainMenuWidget = CreateWidget<UVoltraceMainMenuWidget>(this, MainMenuWidgetClass);
	if (!MainMenuWidget)
	{
		return;
	}

	MainMenuWidget->AddToViewport();

	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(MainMenuWidget->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
	bShowMouseCursor = true;
}