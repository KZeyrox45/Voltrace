#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "VoltracePlayerController.generated.h"


class UInputAction;
class UInputMappingContext;
class UVoltraceHUDWidget;
class UVoltracePauseMenuWidget;

UCLASS()
class VOLTRACE_API AVoltracePlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	// HUD widget, to allow other layers (characters) to update the hint line
	UVoltraceHUDWidget* GetHUDWidget() const { return HUDWidget; }

	// Open (true) or close (false) the pause menu
	void SetPauseMenuOpen(bool bOpen);

	// Debug command: deal damage to a Pawn. Type in the console: DebugDamage 30
	UFUNCTION(Exec)
	void DebugDamage(float Amount);

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	void OnPausePressed();
	void ApplyGameInputMode();
	void RestoreSavedGame();
	void BindToPawnHealth();
	void Respawn();

	UFUNCTION()
	void HandleHealthChanged(float Health, float MaxHealth);

	UFUNCTION()
	void HandleDeath();

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UVoltraceHUDWidget> HUDWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UVoltracePauseMenuWidget> PauseMenuWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> UIMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;

	// Time from death to resurrection, in seconds
	UPROPERTY(EditDefaultsOnly, Category = "Death", meta = (ClampMin = "0.0"))
	float RespawnDelay = 2.f;

private:
	UPROPERTY(Transient)
	TObjectPtr<UVoltraceHUDWidget> HUDWidget;

	UPROPERTY(Transient)
	TObjectPtr<UVoltracePauseMenuWidget> PauseMenuWidget;

	FTimerHandle RespawnTimerHandle;

	bool bIsMenuOpen = false;
};
