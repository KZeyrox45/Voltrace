#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VoltraceMainMenuWidget.generated.h"

class UButton;
class UWorld;

UCLASS()
class VOLTRACE_API UVoltraceMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnPlayClicked();

	UFUNCTION()
	void OnContinueClicked();

	UFUNCTION()
	void OnQuitClicked();

	// The Widget Blueprint must contain two Buttons with the exact names shown below (ensure "Is Variable" is checked)
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ContinueButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> PlayButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> QuitButton;

	// The level will load when 'Play' is pressed. Soft reference: do not load this level along with the menu
	UPROPERTY(EditDefaultsOnly, Category = "Game")
	TSoftObjectPtr<UWorld> GameLevel;
};
