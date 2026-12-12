#include "VoltracePlayerController.h"

#include "Blueprint/UserWidget.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/Pawn.h"
#include "HealthComponent.h"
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
	// as the viewport may still be in the process of handling the screen transition
	ApplyGameInputMode();
	GetWorldTimerManager().SetTimerForNextTick(this, &AVoltracePlayerController::ApplyGameInputMode);
	GetWorldTimerManager().SetTimerForNextTick(this, &AVoltracePlayerController::RestoreSavedGame);
	GetWorldTimerManager().SetTimerForNextTick(this, &AVoltracePlayerController::BindToPawnHealth);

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

void AVoltracePlayerController::BindToPawnHealth()
{
	APawn* ControlledPawn = GetPawn();
	UHealthComponent* HealthComponent = ControlledPawn ? ControlledPawn->FindComponentByClass<UHealthComponent>() : nullptr;
	if (!HealthComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Health] No health component on pawn %s"), *GetNameSafe(ControlledPawn));
		return;
	}

	HealthComponent->OnHealthChanged.AddUniqueDynamic(this, &AVoltracePlayerController::HandleHealthChanged);
	HealthComponent->OnDeath.AddUniqueDynamic(this, &AVoltracePlayerController::HandleDeath);

	// Push the initial value to the health bar
	HandleHealthChanged(HealthComponent->GetHealth(), HealthComponent->GetMaxHealth());
}

void AVoltracePlayerController::HandleHealthChanged(float Health, float MaxHealth)
{
	if (HUDWidget && MaxHealth > 0.f)
	{
		HUDWidget->SetHealthPercent(Health / MaxHealth);
	}
}

void AVoltracePlayerController::HandleDeath()
{
	UE_LOG(LogTemp, Display, TEXT("[Health] Player died, respawn in %.1f s"), RespawnDelay);

	if (HUDWidget)
	{
		HUDWidget->ShowDeathMessage(true);
	}

	if (APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->DisableInput(this);
	}
	if (const ACharacter* ControlledCharacter = GetCharacter())
	{
		ControlledCharacter->GetCharacterMovement()->DisableMovement();
	}

	GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &AVoltracePlayerController::Respawn, RespawnDelay, false);
}

void AVoltracePlayerController::Respawn()
{
	UGameInstance* GameInstance = GetGameInstance();
	UVoltraceSaveSubsystem* SaveSubsystem = GameInstance ? GameInstance->GetSubsystem<UVoltraceSaveSubsystem>() : nullptr;

	// If this attempt has passed a checkpoint, resume from there; otherwise, restart the level
	if (SaveSubsystem && SaveSubsystem->HasRunCheckpoint())
	{
		SaveSubsystem->RequestLoadOnNextLevel();
	}

	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this, true)));
}

void AVoltracePlayerController::DebugDamage(float Amount)
{
	UGameplayStatics::ApplyDamage(GetPawn(), Amount, this, GetPawn(), UDamageType::StaticClass());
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
