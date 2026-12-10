#include "VoltraceMenuPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "TimerManager.h"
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

	ApplyMenuInputMode();
	GetWorldTimerManager().SetTimerForNextTick(this, &AVoltraceMenuPlayerController::ApplyMenuInputMode);
}

void AVoltraceMenuPlayerController::ApplyMenuInputMode()
{
	if (!MainMenuWidget)
	{
		return;
	}

	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(MainMenuWidget->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
	bShowMouseCursor = true;

	UE_LOG(LogTemp, Warning, TEXT("[Input] UIOnly applied. Controller=%s"), *GetNameSafe(this));
}