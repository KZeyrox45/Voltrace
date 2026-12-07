#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VoltraceHUDWidget.generated.h"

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

protected:
	virtual void NativeConstruct() override;

	// Widget Blueprint must have a TextBlock with the correct name "PromptText" (tick "Is Variable")
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PromptText;
};
