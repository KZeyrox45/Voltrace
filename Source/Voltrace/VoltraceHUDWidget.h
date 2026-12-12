#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VoltraceHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;


UCLASS()
class VOLTRACE_API UVoltraceHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// Show interaction suggestions
	void ShowPrompt(const FText& Text);

	// Hide suggestions
	void HidePrompt();

	// Sets the health bar based on a ratio from 0 to 1
	void SetHealthPercent(float Percent);

	// Shows or hides the death notification message
	void ShowDeathMessage(bool bShow);

protected:
	virtual void NativeConstruct() override;

	// Widget Blueprint must have a TextBlock with the correct name "PromptText" (tick "Is Variable")
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PromptText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DeathText;
};
