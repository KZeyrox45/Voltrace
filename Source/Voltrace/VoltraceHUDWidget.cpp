#include "VoltraceHUDWidget.h"

#include "Components/TextBlock.h"

void UVoltraceHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	HidePrompt();
}

void UVoltraceHUDWidget::ShowPrompt(const FText& Text)
{
	if (PromptText)
	{
		PromptText->SetText(Text);
		PromptText->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}

void UVoltraceHUDWidget::HidePrompt()
{
	if (PromptText)
	{
		PromptText->SetVisibility(ESlateVisibility::Collapsed);
	}
}
