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

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	void OnPausePressed();
	void ApplyGameInputMode();
	void RestoreSavedGame();

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UVoltraceHUDWidget> HUDWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UVoltracePauseMenuWidget> PauseMenuWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> UIMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;

private:
	UPROPERTY(Transient)
	TObjectPtr<UVoltraceHUDWidget> HUDWidget;

	UPROPERTY(Transient)
	TObjectPtr<UVoltracePauseMenuWidget> PauseMenuWidget;

	bool bIsMenuOpen = false;
};
