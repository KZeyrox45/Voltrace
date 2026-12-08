#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VoltracePauseMenuWidget.generated.h"

class UButton;

UCLASS()
class VOLTRACE_API UVoltracePauseMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnResumeClicked();

	UFUNCTION()
	void OnRestartClicked();

	UFUNCTION()
	void OnQuitClicked();

	// Widget Blueprint must have three buttons with the correct names as shown below (tick "Is Variable")
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ResumeButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RestartButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> QuitButton;
};
