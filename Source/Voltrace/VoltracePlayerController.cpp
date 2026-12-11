#include "VoltracePlayerController.h"

#include "Blueprint/UserWidget.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "VoltraceHUDWidget.h"
#include "VoltracePauseMenuWidget.h"
#include "VoltraceSaveSubsystem.h"

void AVoltracePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	// Set the input mode immediately upon entering the screen, and reset it after one tick, 
	// as the viewport may still be processing the screen transition.
	ApplyGameInputMode();
	GetWorldTimerManager().SetTimerForNextTick(this, &AVoltracePlayerController::ApplyGameInputMode);
	GetWorldTimerManager().SetTimerForNextTick(this, &AVoltracePlayerController::RestoreSavedGame);

	if (UIMappingContext)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(UIMappingContext, 10);
		}
	}

	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UVoltraceHUDWidget>(this, HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}
}

void AVoltracePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (PauseAction)
		{
			EnhancedInput->BindAction(PauseAction, ETriggerEvent::Started, this, &AVoltracePlayerController::OnPausePressed);
		}
	}
}

void AVoltracePlayerController::OnPausePressed()
{
	SetPauseMenuOpen(!bIsMenuOpen);
}

void AVoltracePlayerController::SetPauseMenuOpen(bool bOpen)
{
	if (bIsMenuOpen == bOpen)
	{
		return;
	}
	bIsMenuOpen = bOpen;

	UGameplayStatics::SetGamePaused(this, bIsMenuOpen);

	if (bIsMenuOpen)
	{
		if (PauseMenuWidgetClass && !PauseMenuWidget)
		{
			PauseMenuWidget = CreateWidget<UVoltracePauseMenuWidget>(this, PauseMenuWidgetClass);
		}
		if (PauseMenuWidget)
		{
			PauseMenuWidget->AddToViewport(10);
		}

		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		SetInputMode(InputMode);
		bShowMouseCursor = true;
	}
	else
	{
		if (PauseMenuWidget)
		{
			PauseMenuWidget->RemoveFromParent();
		}

		SetInputMode(FInputModeGameOnly());
		bShowMouseCursor = false;
	}
}

void AVoltracePlayerController::ApplyGameInputMode()
{
	if (bIsMenuOpen)
	{
		return;
	}

	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;

	UE_LOG(LogTemp, Warning, TEXT("[Input] GameOnly applied. Controller=%s Pawn=%s Paused=%d"),
		*GetNameSafe(this), *GetNameSafe(GetPawn()), UGameplayStatics::IsGamePaused(this) ? 1 : 0);
}

void AVoltracePlayerController::RestoreSavedGame()
{
	UGameInstance* GameInstance = GetGameInstance();
	if (UVoltraceSaveSubsystem* SaveSubsystem = GameInstance ? GameInstance->GetSubsystem<UVoltraceSaveSubsystem>() : nullptr)
	{
		SaveSubsystem->ApplyPendingLoad(this);
	}
}